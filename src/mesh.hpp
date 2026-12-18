#pragma once
#include "world.hpp"
#include <d3d11.h>
#include <wrl/client.h>
#include <string>
#include <chrono>

namespace village {
// Keep the original triangle offsets for culling, shadows, LOD and instancing.
// Each range of 65535 indices is triangle-aligned and fits 16-bit local
// indices even when none of its vertices are shared.
struct SceneMesh {
    static constexpr UINT span=65535, perPage=12, capacity=span*perPage;
    struct Page {
        Microsoft::WRL::ComPtr<ID3D11Buffer> vertices,indices;
        UINT base[perPage]{};
    };
    struct Status {
        UINT video=0,shared=0,evicted=0,unknown=0;
        uint64_t displaced=0;
    };
    vector<Page> pages;
    UINT bound=UINT_MAX;
    uint64_t vertexBytes=0,indexBytes=0,sourceBytes=0;
    double uploadMs=0,waitMs=0;
    bool audit=false,checked=false,ready=false;
    UINT retried=0,replaced=0,checks=0;
    // One pending copy at a time, even when many pages were displaced.
    struct Transfer {
        Microsoft::WRL::ComPtr<ID3D11Buffer> buffer;
        Microsoft::WRL::ComPtr<ID3D11Query> done;
        UINT target=UINT_MAX;
        vector<DXGI_RESIDENCY> locations;
        size_t next=0;
    } transfer;
    std::chrono::steady_clock::time_point nextCheck{};
    Status initial{},settled{};

    void upload(ID3D11Device*,ID3D11DeviceContext*,const vector<Vertex>&,const vector<uint32_t>&);
    Status inspect(ID3D11Device*,vector<DXGI_RESIDENCY>* locations=nullptr)const;
    void prepare(ID3D11Device*,ID3D11DeviceContext*);
    void checkPressure(ID3D11Device*);
    void advance(ID3D11Device*,ID3D11DeviceContext*);
    std::string report(const Status&)const;
    void draw(ID3D11DeviceContext*,UINT count,UINT first,UINT instances=0,UINT firstInstance=0);
    void unbind(){bound=UINT_MAX;}
};
}
