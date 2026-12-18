#include "mesh.hpp"
#include <dxgi1_4.h>
#include <chrono>
#include <cstring>
#include <sstream>

namespace village {
using Microsoft::WRL::ComPtr;
namespace {
using Clock=std::chrono::steady_clock;
constexpr uint64_t MiB=1048576;

// Bound staging memory during loading. Never poll for an upload during play.
bool drained(ID3D11Device* device,ID3D11DeviceContext* ctx,Clock::time_point deadline){
    ComPtr<ID3D11Query> fence;
    D3D11_QUERY_DESC desc{D3D11_QUERY_EVENT,0};
    if(FAILED(device->CreateQuery(&desc,&fence)))return false;
    ctx->End(fence.Get());
    ctx->Flush();
    BOOL done=FALSE;
    for(;;){
        auto hr=ctx->GetData(fence.Get(),&done,sizeof done,D3D11_ASYNC_GETDATA_DONOTFLUSH);
        if(hr!=S_FALSE)return hr==S_OK&&done;
        if(Clock::now()>=deadline)return false;
        Sleep(1);
    }
}
void create(ID3D11Device* device,UINT bind,UINT bytes,const void* data,ComPtr<ID3D11Buffer>& dst){
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth=bytes;desc.BindFlags=bind;desc.Usage=D3D11_USAGE_IMMUTABLE;
    D3D11_SUBRESOURCE_DATA source{data,0,0};
    if(FAILED(device->CreateBuffer(&desc,&source,&dst)))throw std::runtime_error("Cannot upload scene geometry");
}
}

void SceneMesh::upload(ID3D11Device* device,ID3D11DeviceContext* ctx,
                       const vector<Vertex>& vertices,const vector<uint32_t>& indices){
    if(indices.size()%3||indices.empty()||indices.size()>UINT_MAX)
        throw std::runtime_error("Invalid scene geometry");
    const auto begin=Clock::now();
    sourceBytes=vertices.size()*sizeof(Vertex)+indices.size()*sizeof(UINT);
    vector<Vertex> packed;
    vector<uint16_t> local;
    // One-based global IDs make old references expire at each span without
    // clearing a multi-million-entry table or hashing all nine vertex words.
    vector<UINT> remap(vertices.size());
    UINT emitted=0;
    packed.reserve(capacity);
    local.reserve(capacity);
    const auto n=UINT(indices.size());
    bool throttle=true;
    uint64_t pending=0;
    for(UINT start=0;start<n;){
        auto& page=pages.emplace_back();
        packed.clear();local.clear();
        UINT end=start+min(n-start,capacity);
        for(UINT first=start;first<end;){
            UINT base=UINT(packed.size());
            page.base[(first-start)/span]=base;
            const UINT previous=emitted;
            UINT limit=first+min(end-first,span);
            for(UINT j=first;j<limit;j++){
                UINT source=indices[j];
                if(source>=remap.size())throw std::runtime_error("Invalid scene vertex index");
                auto& id=remap[source];
                if(id<=previous){
                    id=++emitted;
                    packed.push_back(vertices[source]);
                }
                local.push_back(uint16_t(id-previous-1));
            }
            first=limit;
        }
        if(audit)for(UINT j=start;j<end;j++){
            UINT i=page.base[(j-start)/span]+local[j-start];
            if(i>=packed.size()||memcmp(&packed[i],&vertices.at(indices[j]),sizeof(Vertex)))
                throw std::runtime_error("Scene mesh round trip mismatch");
        }
        UINT v=UINT(packed.size()*sizeof(Vertex)),i=UINT(local.size()*sizeof(uint16_t));
        create(device,D3D11_BIND_VERTEX_BUFFER,v,packed.data(),page.vertices);
        create(device,D3D11_BIND_INDEX_BUFFER,i,local.data(),page.indices);
        vertexBytes+=v;indexBytes+=i;pending+=v+i;
        if(pending>=64*MiB){
            if(throttle){
                auto t=Clock::now();
                throttle=drained(device,ctx,t+std::chrono::milliseconds(30));
                waitMs+=std::chrono::duration<double,std::milli>(Clock::now()-t).count();
            }else ctx->Flush();
            pending=0;
        }
        start=end;
    }
    uploadMs=std::chrono::duration<double,std::milli>(Clock::now()-begin).count();
}

void SceneMesh::draw(ID3D11DeviceContext* ctx,UINT count,UINT first,UINT instances,UINT firstInstance){
    while(count){
        UINT index=first/capacity,offset=first%capacity,part=offset/span;
        auto& page=pages[index];
        if(bound!=index){
            UINT stride=sizeof(Vertex),zero=0;
            ctx->IASetVertexBuffers(0,1,page.vertices.GetAddressOf(),&stride,&zero);
            ctx->IASetIndexBuffer(page.indices.Get(),DXGI_FORMAT_R16_UINT,0);
            bound=index;
        }
        UINT size=min(count,span-offset%span);
        if(instances)ctx->DrawIndexedInstanced(size,instances,offset,page.base[part],firstInstance);
        else ctx->DrawIndexed(size,offset,page.base[part]);
        count-=size;first+=size;
    }
}

SceneMesh::Status SceneMesh::inspect(ID3D11Device* device,vector<DXGI_RESIDENCY>* locations)const{
    ComPtr<IDXGIDevice> dx;
    vector<IUnknown*> resources;
    for(auto& page:pages){
        resources.push_back(page.vertices.Get());resources.push_back(page.indices.Get());
    }
    vector<DXGI_RESIDENCY> state(resources.size());
    if(!resources.empty()&&SUCCEEDED(device->QueryInterface(IID_PPV_ARGS(&dx)))&&
       FAILED(dx->QueryResourceResidency(resources.data(),state.data(),UINT(resources.size()))))
        std::fill(state.begin(),state.end(),DXGI_RESIDENCY{});
    Status status;
    for(size_t i=0;i<state.size();i++){
        switch(state[i]){
        case DXGI_RESIDENCY_FULLY_RESIDENT:++status.video;continue;
        case DXGI_RESIDENCY_RESIDENT_IN_SHARED_MEMORY:++status.shared;break;
        case DXGI_RESIDENCY_EVICTED_TO_DISK:++status.evicted;break;
        default:++status.unknown;continue;
        }
        D3D11_BUFFER_DESC desc{};
        (i%2?pages[i/2].indices:pages[i/2].vertices)->GetDesc(&desc);
        status.displaced+=desc.ByteWidth;
    }
    if(locations)*locations=std::move(state);
    return status;
}

// Reinspect on sustained frame loss, not in the normal frame loop. A
// transient spike is not evidence that a particular allocation was evicted.
void SceneMesh::checkPressure(ID3D11Device* device){
    if(!checked||!transfer.locations.empty()||Clock::now()<nextCheck)return;
    nextCheck=Clock::now()+std::chrono::seconds(10);
    ++checks;
    settled=inspect(device,&transfer.locations);
    if(!settled.displaced)transfer={};
}

// Keep each source until a GPU event confirms the copy is complete and
// DXGI reports its replacement in video memory. No waiting during play.
void SceneMesh::advance(ID3D11Device* device,ID3D11DeviceContext* ctx){
    auto& t=transfer;
    if(t.locations.empty())return;
    auto resource=[&](size_t index)->ComPtr<ID3D11Buffer>&{
        return index%2?pages[index/2].indices:pages[index/2].vertices;
    };
    if(t.buffer){
        BOOL done=FALSE;
        auto hr=ctx->GetData(t.done.Get(),&done,sizeof done,D3D11_ASYNC_GETDATA_DONOTFLUSH);
        if(hr==S_FALSE)return;
        if(FAILED(hr)||!done){t={};return;}
        IUnknown* candidate=t.buffer.Get();
        DXGI_RESIDENCY state{};
        ComPtr<IDXGIDevice> dx;
        if(SUCCEEDED(device->QueryInterface(IID_PPV_ARGS(&dx)))&&
           SUCCEEDED(dx->QueryResourceResidency(&candidate,&state,1))&&state==DXGI_RESIDENCY_FULLY_RESIDENT){
            resource(t.target)=std::move(t.buffer);
            ++replaced;
            unbind();
        }
        t.buffer.Reset();
    }
    while(t.next<t.locations.size()){
        const auto index=t.next++;
        if(t.locations[index]!=DXGI_RESIDENCY_RESIDENT_IN_SHARED_MEMORY&&
           t.locations[index]!=DXGI_RESIDENCY_EVICTED_TO_DISK)continue;
        auto& source=resource(index);
        D3D11_BUFFER_DESC desc{};
        source->GetDesc(&desc);
        ComPtr<IDXGIDevice> dx;
        ComPtr<IDXGIAdapter> adapter;
        ComPtr<IDXGIAdapter3> info;
        DXGI_ADAPTER_DESC card{};
        DXGI_QUERY_VIDEO_MEMORY_INFO budget{};
        if(FAILED(device->QueryInterface(IID_PPV_ARGS(&dx)))||FAILED(dx->GetAdapter(&adapter))||
           FAILED(adapter.As(&info))||FAILED(adapter->GetDesc(&card))||card.DedicatedVideoMemory<4096*MiB||
           FAILED(info->QueryVideoMemoryInfo(0,DXGI_MEMORY_SEGMENT_GROUP_LOCAL,&budget))||
           budget.CurrentUsage+desc.ByteWidth+128*MiB>budget.Budget)break;

        ++retried;
        D3D11_QUERY_DESC event{D3D11_QUERY_EVENT,0};
        if(!t.done&&FAILED(device->CreateQuery(&event,&t.done)))break;
        desc.Usage=D3D11_USAGE_DEFAULT;
        if(FAILED(device->CreateBuffer(&desc,nullptr,&t.buffer)))break;
        t.target=UINT(index);
        t.buffer->SetEvictionPriority(DXGI_RESOURCE_PRIORITY_HIGH);
        ctx->CopyResource(t.buffer.Get(),source.Get());
        ctx->End(t.done.Get());
        return;
    }
    t={};
    settled=inspect(device);
}

void SceneMesh::prepare(ID3D11Device* device,ID3D11DeviceContext* ctx){
    checked=true;
    ready=drained(device,ctx,Clock::now()+std::chrono::milliseconds(500));
    initial=settled=inspect(device,&transfer.locations);
    if(!initial.displaced){transfer={};return;}
    // Bound the load-time retry. Pending work can finish asynchronously.
    auto deadline=Clock::now()+std::chrono::milliseconds(600);
    while(!transfer.locations.empty()&&Clock::now()<deadline){
        auto before=retried;
        advance(device,ctx);
        if(before!=retried)ctx->Flush();
        else if(transfer.buffer)Sleep(1);
    }
    if(!transfer.locations.empty())settled=inspect(device);
}

std::string SceneMesh::report(const Status& state)const{
    std::ostringstream out;
    out<<"pages="<<pages.size()<<" vb_MiB="<<double(vertexBytes)/MiB
       <<" ib_MiB="<<double(indexBytes)/MiB<<" raw_MiB="<<double(sourceBytes)/MiB
       <<" video="<<state.video<<" shared="<<state.shared<<" evicted="<<state.evicted
       <<" unknown="<<state.unknown<<" displaced_MiB="<<double(state.displaced)/MiB
       <<" initial_displaced_MiB="<<double(initial.displaced)/MiB
       <<" checks="<<checks<<" retries="<<retried<<" replaced="<<replaced<<" ready="<<ready
       <<" upload_ms="<<uploadMs<<" wait_ms="<<waitMs;
    return out.str();
}
}
