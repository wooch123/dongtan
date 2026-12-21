const $=s=>document.querySelector(s);
const node=(tag,value='',cls='')=>{
  const e=document.createElement(tag);
  e.textContent=value;
  e.className=cls;
  return e;
};
const row=(...items)=>{const r=node('div','','row');r.append(...items);return r;};
const time=(v,seconds=false)=>new Intl.DateTimeFormat('ko-KR',{
  timeZone:'Asia/Seoul',month:'2-digit',day:'2-digit',hour:'2-digit',minute:'2-digit',
  second:seconds?'2-digit':undefined,hourCycle:'h23'
}).format(new Date(v));
async function request(path,body) {
  const r=await fetch('/live/'+path,{cache:'no-store',method:body?'POST':'GET',body,
    signal:AbortSignal.timeout(path.startsWith('photo/')?60000:9000)});
  if(!r.ok) throw Error('Request failed');
  return path.startsWith('photo/')?r.arrayBuffer():r.json();
}
const album=$('#boards'), message=$('#photo-status'), pair=$('#pair'), viewer=$('#viewer');
let list=[], revision, running=false, sequence=0, url, secret, device, expires=0;
const active = {};
function drawTask(role,item,now,offline) {
  const area=$('#team-'+role);
  const delayed=item?.state==='running' && (Date.parse(now)-Date.parse(item.updated)>15*60000);
  const id=JSON.stringify([item,delayed,offline,revision]);
  if(active[role]===id) return;
  active[role]=id;
  const open=area.querySelector('details')?.open;
  const h=node('h3');
  h.append(node('b',role.toUpperCase()),role==='a'?'이동 · 보도 · 통합':'건물 · 상가 · 설비');
  const label=offline?'연결 끊김':!item?'보고 대기':delayed?'15분 이상 보고 없음':
    {running:'진행 중',done:'완료',paused:'보류'}[item.state];
  area.replaceChildren(row(h,node('span',label,'flag'+(delayed||offline||item?.state==='paused'?' warn':''))));
  if(!item) { area.append(node('p','등록된 작업이 없습니다.')); return; }
  const {stages,done,title,state,updated,photo}=item;
  const pct=Math.floor(done/stages.length*100);
  const name=row(node('span',title),node('span',pct+'%','percent'));
  name.classList.add('name');
  const bar=node('progress');
  bar.max=stages.length;
  bar.value=done;
  bar.setAttribute('aria-label',role.toUpperCase()+' 완료 단계');
  const step=node('div','','step');
  step.append(node('b',done+' / '+stages.length),state==='done'?'모든 단계 완료':stages[done]);
  const details=node('details'), ordered=node('ol');
  stages.forEach((stage,i)=>ordered.append(node('li',(i<done?'✓ ':i===done?'▶ ':'○ ')+stage,i<done?'complete':'')));
  details.append(node('summary','단계별 현황'),ordered);
  details.open=!!open;
  const last=node('time','보고 '+time(updated,true)+' KST');
  last.dateTime=updated;
  area.append(name,bar,step,row(details,last));
  if(state==='done' && photo) {
    if(list.some(x=>x.id===photo)){
      const jump=node('button','비교 사진 보기 ↓','photo-link');
      jump.onclick=()=>{ choose(photo); $('#photos').scrollIntoView(); };
      area.append(jump);
    } else area.append(node('p','비교 사진 전송 대기 중'));
  }
}
function clearBoard(){
  ++sequence;
  if(viewer.open) viewer.close();
  $('#board').hidden=true;
  $('#picture').removeAttribute('src');
  if(url) URL.revokeObjectURL(url);
  url=undefined;
}
async function choose(id){
  clearBoard();
  const n=list.findIndex(x=>x.id===id);
  if(n<0) return;
  const current=sequence, entry=list[n];
  album.value=entry.id;
  $('#newer').disabled=n===0;
  $('#older').disabled=n===list.length-1;
  $('#latest').hidden=n===0;
  $('#board-info').textContent=time(entry.at)+' KST 등록 · '+entry.commit.slice(0,7)+' · '+(n+1)+' / '+list.length;
  const link=$('#naver');
  link.hidden=!entry.url;
  if(entry.url) link.href=entry.url;
  else link.removeAttribute('href');
  if(!secret) {
    message.textContent='사진은 승인된 기기에서 열립니다. 왼쪽은 네이버 거리뷰, 오른쪽은 구현 화면입니다.';
    return;
  }
  message.textContent='비교 사진을 여는 중입니다.';
  try{
    const payload=await request('photo/'+entry.blob);
    if(current!==sequence) return;
    const bytes=await crypto.subtle.decrypt({name:'AES-GCM',iv:payload.slice(0,12),
      additionalData:new TextEncoder().encode(entry.id)},secret,payload.slice(12));
    if(current!==sequence) return;
    url=URL.createObjectURL(new Blob([bytes],{type:'image/png'}));
    const img=$('#picture');
    img.src=url;
    await img.decode();
    if(current!==sequence) return;
    $('#board').hidden=false;
    message.textContent='완료된 비교판 · '+img.naturalWidth+' × '+img.naturalHeight+' px';
  } catch {
    if(current===sequence) message.textContent='사진을 열지 못했습니다. 새로고침 버튼으로 다시 시도해 주세요.';
  }
}
function fillAlbum(rows){
  const old=album.value, follow=!old || old===list[0]?.id;
  list=rows;
  $('#gallery').hidden=!list.length;
  $('#total').textContent=list.length+'개';
  if(!list.length) { message.textContent='비교판이 등록되면 이곳에 표시됩니다.';return; }
  album.replaceChildren(...list.map(x=>new Option(x.title+' · '+x.id.slice(4,6)+'.'+x.id.slice(6,8),x.id)));
  choose(!follow && list.some(x=>x.id===old)?old:list[0].id);
}
album.onchange=()=>choose(album.value);
$('#older').onclick=()=>choose(list[album.selectedIndex+1].id);
$('#newer').onclick=()=>choose(list[album.selectedIndex-1].id);
$('#latest').onclick=()=>choose(list[0].id);
$('#zoom').onclick=$('#full').onclick=()=>{
  if(!url) return;
  $('#viewer-title').textContent=list[album.selectedIndex].title;
  $('#scroll img').src=url;
  $('#scroll').classList.remove('fit');
  $('#fit').textContent='화면에 맞추기';
  viewer.showModal();
  $('#scroll').scrollTo(0,0);
};
$('#fit').onclick=()=>{
  const fit=$('#scroll').classList.toggle('fit');
  $('#fit').textContent=fit?'원본 크기로':'화면에 맞추기';
};
$('#close').onclick=()=>viewer.close();
viewer.onclose=()=>$('#scroll img').removeAttribute('src');

// Only the public half leaves this browser. The non-exportable private key is kept by IndexedDB.
function storage(value){
  return new Promise((resolve,reject)=>{
    const open=indexedDB.open('dongtan-viewer',1);
    open.onupgradeneeded=()=>open.result.createObjectStore('local');
    open.onerror=()=>reject(open.error);
    open.onsuccess=()=>{
      const db=open.result;
      const tx=db.transaction('local',value===undefined?'readonly':'readwrite');
      const store=tx.objectStore('local');
      const req=value===undefined ? store.get('device') : value===null ? store.delete('device') : store.put(value,'device');
      tx.oncomplete=()=>{db.close();resolve(req.result);};
      tx.onabort=()=>{db.close();reject(tx.error);};
    };
  });
}
async function unlock(){
  const current=device;
  if(!current || secret) return;
  const {wrapped}=await request('key/'+current.code);
  if(!wrapped || device!==current) return;
  const bytes=Uint8Array.from(atob(wrapped),c=>c.charCodeAt(0));
  const key=await crypto.subtle.unwrapKey('raw',bytes,current.keys.privateKey,'RSA-OAEP',
    {name:'AES-GCM'},false,['decrypt']);
  if(device!==current || secret) return;
  secret=key;
  pair.textContent='이 기기 연결 해제';
  $('#enroll').hidden=true;
  expires=0;
  if(list.length) choose(album.value);
}
function showCode(){
  $('#code').textContent=device.code;
  $('#enroll').hidden=false;
  pair.textContent='승인 코드 다시 요청';
}
pair.onclick=async()=>{
  pair.disabled=true;
  try{
    if(secret){
      if(!confirm('이 브라우저의 열람 키를 지울까요? 다시 보려면 새 승인이 필요합니다.')) return;
      await storage(null);
      device=secret=null;
      pair.textContent='이 기기 연결';
      clearBoard();
      if(list.length) choose(album.value);
      return;
    }
    const keys=device?.keys || await crypto.subtle.generateKey({
      name:'RSA-OAEP',modulusLength:2048,publicExponent:new Uint8Array([1,0,1]),hash:'SHA-256'
    },false,['wrapKey','unwrapKey']);
    const pub=await crypto.subtle.exportKey('spki',keys.publicKey);
    const digest=await crypto.subtle.digest('SHA-256',pub);
    const code=[...new Uint8Array(digest).slice(0,8)].map(x=>x.toString(16).padStart(2,'0')).join('');
    if((await request('pair',pub)).code!==code) throw Error('Device mismatch');
    expires=Date.now()+600000;
    device={keys,code,expires};
    await storage(device);
    showCode();
    await unlock();
  } catch {message.textContent='기기를 연결하지 못했습니다. 브라우저의 사이트 저장 권한과 연결 상태를 확인해 주세요.';}
  finally {pair.disabled=false;}
};
async function restore(){
  try {
    device=await storage();
    if(device) {
      expires=device.expires;
      if(expires>Date.now()) showCode();
      await unlock();
    }
  } catch {message.textContent='기기 승인 상태를 확인하지 못했습니다.';}
  finally {pair.disabled=false;}
}
let last={};
async function poll(){
  if(running) return;
  running=true;
  try{
    last=await request('now');
    $('#clock').textContent='3초마다 확인 · '+time(last.time,true).split(' ').pop();
    $('#clock').className='connected';
    // A publication must not close an enlarged photo or reset the reader's scroll position.
    if(revision!==last.revision && !viewer.open) {
      const rows=await request('album');
      if(!viewer.open) {
        fillAlbum(rows);
        revision=last.revision;
      }
    }
    for(const role of ['a','b']) drawTask(role,last[role],last.time,false);
    if(device && !secret && expires>Date.now()) await unlock();
    if(!secret && expires && expires<Date.now()){
      $('#enroll').hidden=true;expires=0;
      message.textContent='승인 요청이 만료되었습니다. 코드를 다시 요청해 주세요.';
    }
  } catch{
    $('#clock').textContent='연결 지연 · 재시도 중';
    $('#clock').className='';
    for(const role of ['a','b']) drawTask(role,last[role],last.time,true);
  } finally {running=false;}
}
$('#refresh').addEventListener('click',()=>{poll(); if(secret && list.length && $('#board').hidden) choose(album.value);});
viewer.addEventListener('close',()=>{if(revision!==last.revision) poll();});
document.addEventListener('visibilitychange',()=>{if(!document.hidden) poll();});
restore();
poll();
setInterval(()=>{if(!document.hidden) poll();},3000);
