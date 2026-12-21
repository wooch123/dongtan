const el=id=>document.getElementById(id);
const labels={survey:'거리뷰 조사',design:'구현·디자인',build:'빌드',test:'성능·충돌 검사',merge:'통합',
  publish:'비교판·게시',tools:'계측·도구',coord:'작업 조율',wait:'승인·협업 대기',unknown:'상태 미확인'};
const stamp=new Intl.DateTimeFormat('ko-KR',{month:'numeric',day:'numeric',timeZone:'Asia/Seoul',
  hour:'2-digit',minute:'2-digit',hourCycle:'h23'});
const duration=ms=>{
  const s=Math.floor(ms/1000), m=Math.floor(s/60);
  return m>=60?Math.floor(m/60)+'시간 '+m%60+'분':(m?m+'분 ':'')+s%60+'초';
};
const percent=(ms,total)=>total?(ms/total*100).toFixed(1)+'%':'—';
function node(tag,text){
  const item=document.createElement(tag);
  item.textContent=text;
  return item;
}
let data,role='all';
function draw(){
  if(!data)return;
  const both=role==='all';
  const selected=both?Object.values(data.stations):[data.stations[role]];
  const sum=get=>selected.reduce((n,s)=>n+get(s),0);
  const elapsed=sum(s=>s.elapsed), byReason=k=>sum(s=>s.reasons[k]);
  const reuse=data.reuse.filter(item=>both||item.role===role);
  const sorted=Object.entries(labels).map(([k,label])=>[k,label,sum(s=>s.totals[k])])
     .filter(row=>row[2]>0).sort((a,b)=>b[2]-a[2]);
  const idle=sum(s=>s.totals.wait), lost=sum(s=>s.totals.unknown);
  const repeat=byReason('repeat'),retry=byReason('retry');
  const period=stamp.format(data.from)+' – '+stamp.format(data.until)+' KST';
  el('period').textContent=period+' · 경과 '+duration(data.until-data.from)+(Date.now()-data.until>120000?' · 마지막 집계':'');
  const stats=[[both?'두 PC 누적':'기록 시간',duration(elapsed)],['대기 비중',percent(idle,elapsed)],
    ['불필요한 반복',duration(repeat)],['결과 재사용',reuse.length+'건']];
  el('numbers').replaceChildren(...stats.map(([title,value])=>{
    const item=node('div',title); item.append(node('strong',value)); return item;
  }));
  el('distribution').replaceChildren(...sorted.map(([kind,title,value])=>{
    const item=node('div',''),bar=document.createElement('progress');
    bar.max=elapsed;bar.value=value;bar.setAttribute('aria-label',title);
    item.dataset.kind=kind;
    item.append(node('span',title),bar,node('span',duration(value)),node('b',percent(value,elapsed)));
    return item;
  }));
  const main=sorted.find(([k])=>!['unknown','wait'].includes(k));
  const focus=[
    [lost,'미확인','단계 보고가 누락된 구간부터 확인합니다.'],
    [idle,'대기','관련 검사를 묶어 요청하고 승인 중에는 독립 작업을 진행합니다.'],
    [retry,'실패 후 재시도','실패한 구간을 먼저 수정하고 통합본에서 전체 검사를 진행합니다.'],
    [repeat,'중복','같은 자료와 코드에서 통과한 검사를 찾아 다음 실행에서 제외합니다.']
  ].sort((a,b)=>b[0]-a[0])[0];
  const advice=focus[0]>elapsed*.05 ?
    focus[1]+' 비중이 '+percent(focus[0],elapsed)+'입니다. '+focus[2]:
    main&&['test','build'].includes(main[0])?'변경된 구역을 먼저 검사하고 전체 검사는 두 작업을 합친 뒤 진행합니다.':
    '이미 확인한 거리뷰와 기준 화면을 먼저 사용하고 달라진 지점만 다시 촬영합니다.';
  el('insight').textContent=(main?'작업 중 '+main[1]+' 비중이 '+percent(main[2],elapsed)+'로 가장 큽니다. ':'')+advice;
  const audit=el('validation'),v=data.validation;
  if(audit){
    audit.hidden=role==='b'||!v;
    if(!audit.hidden){
      audit.replaceChildren(node('b','A 통합 검사 기록'),node('span',
        '실행 '+v.executed+'건 중 실패 '+v.failed+'건 · 통과 후 동일 조건 재실행 후보 '+v.repeatCandidates+
        '건 · 근거 확인 후 재사용 '+v.reused+'건 · 근거 미확인 '+v.unverified+'건'));
    }
  }
  const trend=el('trend');
  trend.hidden=true;
  if(selected.every(s=>s.prior&&s.recent)){
    const times=key=>['prior','recent'].map(w=>sum(s=>s[w][key]));
    const windows=times('elapsed');
    const pair=key=>times(key).map((n,i)=>percent(n,windows[i])).join(' → ');
    const coverage=windows.map(duration).join(' → ');
    trend.hidden=false;
    trend.textContent='직전 15분 → 최근 15분  ·  기록 '+coverage+
      '  ·  대기 '+pair('wait')+'  ·  실패 후 재시도 '+pair('retry')+'  ·  중복 '+pair('repeat')+
      '  ·  미확인 '+pair('unknown');
  }
  el('reasons').textContent='변경 후 재검사 '+duration(byReason('change'))+' · 실패 후 재시도 '+duration(retry)+
    ' · 필수 통합 검사 '+duration(byReason('control'))+' · 불필요한 반복 '+duration(repeat)+' ('+percent(repeat,elapsed)+')';
  el('evidence').replaceChildren(...reuse.slice().reverse().map(item=>node('li',
    item.role.toUpperCase()+' · '+item.name+' · '+stamp.format(item.at))));
  el('hourly').replaceChildren(node('b','두 PC 합계 · 한국 시간'),...Object.entries(data.hours).sort().map(([time,row])=>{
    const list=Object.entries(row).filter(([,ms])=>ms).sort((a,b)=>b[1]-a[1]);
    return node('p',stamp.format(+time)+'  —  '+list.map(([k,ms])=>labels[k]+' '+duration(ms)).join(' · '));
  }));
}
const buttons=el('roles').querySelectorAll('button');
for(const button of buttons)button.addEventListener('click',()=>{
  role=button.dataset.role;
  for(const other of buttons)other.setAttribute('aria-pressed',String(other===button));
  draw();
});
let pending=false;
async function update(){
  if(pending||document.hidden)return;
  pending=true;
  try{
    const res=await fetch('/live/effort',{cache:'no-store',signal:AbortSignal.timeout(8000)});
    if(!res.ok)throw Error();
    const report=await res.json();
    if(!report){el('period').textContent='첫 시간 기록을 기다립니다.';return;}
    data=report;draw();
  }catch{el('period').textContent=data?'연결 지연 · 마지막 집계 '+stamp.format(data.until):'시간 기록 연결 대기 중';}
  finally{pending=false;}
}
el('refresh').addEventListener('click',update);
document.addEventListener('visibilitychange',update);
setInterval(update,25000);
update();
