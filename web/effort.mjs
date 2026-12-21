// Convert reported transitions into non-overlapping per-workstation intervals.
// No estimate of CPU utilization or of "time saved" is inferred from these clocks.
export const labels={
  survey:'거리뷰 조사',design:'구현·디자인',build:'빌드',test:'성능·충돌 검사',merge:'통합',
  publish:'비교판·게시',tools:'계측·도구',coord:'작업 조율',wait:'승인·협업 대기',unknown:'상태 미확인'
};
export function classify(stage) {
  for (const [id,match] of Object.entries({
    wait:/대기|보류/, tools:/지표|계측|모니터|도구/, survey:/거리뷰|조사|판독|대조/,
    publish:/비교판|사진|게시|발행|업로드/, build:/빌드|컴파일/,
    test:/검증|검사|재현|성능|테스트/,merge:/통합|병합/,coord:/인계|배정|협의/
  })) if (match.test(stage)) return id;
  return 'design';
}
const levels=['first','change','retry','repeat','control'];
const zero=()=>Object.fromEntries(Object.keys(labels).map(k=>[k,0]));
const quarter=15*60000;
export function account(events, pauses, from, until, compare=true) {
  const stations={}, keys=new Set(), hours={};
  for(const role of ['a','b']) {
    const totals=zero(), reasons=Object.fromEntries(levels.map(k=>[k,0]));
    const samples=events.filter(e=>e.role===role && Date.parse(e.updated)<=until)
      .sort((a,b)=>Date.parse(a.updated)-Date.parse(b.updated));
    const waits=pauses.filter(p=>p.role===role && p.start<p.end).sort((a,b)=>a.start-b.start);
    let last=0,done=0,elapsed=0;
    function count(kind,start,end,reason){
      if(end<=start)return;
      const length=end-start;
      elapsed+=length;
      totals[kind]+=length;
      if(kind!=='wait' && kind!=='unknown')reasons[reason]+=length;
      while(start<end) {
        const hour=Math.floor(start/3600000)*3600000, stop=Math.min(hour+3600000,end);
        const values=hours[hour]??=zero();
        values[kind]+=stop-start;
        start=stop;
      }
    }
    for (const [i,e] of samples.entries()) {
      const t=Date.parse(e.updated);
      last=t;
      if(e.state==='done'){
        const key=role+'|'+(e.photo||t);
        if(t>=from && !keys.has(key)) {done++;keys.add(key);}
        continue;
      }
      const start=Math.max(t,from);
      const stop=i+1<samples.length ? Date.parse(samples[i+1].updated) : until;
      if(stop<=start)continue;
      let pos=start;
      const type=e.state==='paused'?'wait':Object.hasOwn(labels,e.kind)?e.kind:classify(e.stages[e.done]);
      const reason=levels.includes(e.reason)?e.reason:'first';
      const confirmed=Math.min(stop,t+15*60000);
      for(const w of waits) {
        if(w.end<=pos || w.start>=stop)continue;
        if(w.start>pos){
          count(type,pos,Math.min(confirmed,w.start),reason);
          count('unknown',Math.max(pos,confirmed),w.start);
        }
        count('wait',Math.max(w.start,pos),Math.min(w.end,stop));
        pos=Math.min(w.end,stop);
      }
      count(type,pos,confirmed,reason);
      count('unknown',Math.max(pos,confirmed),stop);
    }
    stations[role]={totals,reasons,elapsed,done,last};
  }
  // Use the same silence cutoff and overlap rules for both full windows.
  // No timestamps, raw command text or local task names are published.
  if(compare && until-from>=2*quarter) {
    for(const [i,name] of ['recent','prior'].entries()){
      const end=until-i*quarter;
      const window=account(events,pauses,end-quarter,end,false);
      for(const role of ['a','b']){
        const {totals,reasons,elapsed}=window.stations[role];
        stations[role][name]={elapsed,wait:totals.wait,unknown:totals.unknown,
          retry:reasons.retry,repeat:reasons.repeat};
      }
    }
  }
  return {from,until,stations,hours};
}
export function safeReport(data) {
  const ms=n=>{if(!Number.isSafeInteger(n)||n<0||n>9e12)throw Error('Invalid count');return n;};
  const from=ms(data.from),until=ms(data.until);
  if(until<=from||until-from>24*3600000)throw Error('Window');
  const bag=(object,names)=>Object.fromEntries(names.map(k=>[k,ms(object[k])]));
  const checkSum=o=>Object.values(o).reduce((a,b)=>a+b,0);
  const stations={};
  for(const role of ['a','b']){
    const v=data.stations[role], totals=bag(v.totals,Object.keys(labels)), reasons=bag(v.reasons,levels);
    if(v.elapsed>until-from||checkSum(totals)!==v.elapsed||checkSum(reasons)!==v.elapsed-totals.wait-totals.unknown)throw Error('Overlap');
    stations[role]={totals,reasons,done:ms(v.done),elapsed:ms(v.elapsed),last:ms(v.last)};
    if(v.recent||v.prior){
      if(until-from<2*quarter)throw Error('Short comparison');
      for(const name of ['recent','prior']){
        const part=bag(v[name],['elapsed','wait','unknown','retry','repeat']);
        if(part.elapsed>quarter||checkSum(part)>2*part.elapsed)throw Error('Overlapping periods');
        stations[role][name]=part;
      }
      for(const [key,limit] of Object.entries({elapsed:v.elapsed,wait:totals.wait,unknown:totals.unknown,
          retry:reasons.retry,repeat:reasons.repeat})){
        if(v.recent[key]+v.prior[key]>limit)throw Error('Inconsistent periods');
      }
    }
  }
  const hours={};
  for(const [at,values] of Object.entries(data.hours)){
    if(!/^\d{13}$/.test(at)|| +at%3600000 || +at>until || +at+3600000<=from)throw Error('Hour');
    hours[at]=bag(values,Object.keys(labels));
  }
  for (const kind of Object.keys(labels)){
    if(Object.values(hours).reduce((n,row)=>n+row[kind],0)!==stations.a.totals[kind]+stations.b.totals[kind])throw Error('Hourly mismatch');
  }
  const ids=new Set();
  const reuse=(data.reuse||[]).map(item=>{
    const id=item.role+'|'+item.kind+'|'+item.name;
    if(ids.has(id)||item.at<from||item.at>until||typeof item.name!=='string'||
       !['a','b'].includes(item.role)||!Object.hasOwn(labels,item.kind)|| !/^[a-zA-Z0-9가-힣 .·+()_-]{1,75}$/.test(item.name))throw Error('Reuse');
    ids.add(id);
    return {role:item.role,kind:item.kind,name:item.name,at:ms(item.at)};
  });
  const report={from,until,stations,hours,reuse};
  if(data.validation!==undefined){
    // Collect aggregate counts only. Never pass through commands or log paths.
    const row=bag(data.validation,['executed','failed','repeatCandidates','repeatMs',
      'reused','referenceMs','unverified']);
    if(row.failed>row.executed||row.repeatCandidates>row.executed||
       (!row.repeatCandidates&&row.repeatMs)||(!row.reused&&row.referenceMs)||
       row.repeatMs<row.repeatCandidates||row.referenceMs<row.reused)throw Error('Validation counts');
    report.validation=row;
  }
  return report;
}
