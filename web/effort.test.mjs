import test from 'node:test';
import assert from 'node:assert/strict';
import {account,safeReport,classify} from './effort.mjs';
const from=Date.parse('2026-12-21T23:59:00+09:00'),at=minute=>from+minute*60000;
const event=(role,t,kind,reason,state='running')=>({role,updated:new Date(at(t)).toISOString(),kind,reason,state});
test('validation audit is optional and publishes only consistent counters',()=>{
  const base=account([],[],from,at(25));
  const validation={executed:7,failed:1,repeatCandidates:2,repeatMs:34,reused:3,referenceMs:19,unverified:0};
  assert.equal(safeReport(base).validation,undefined);
  assert.deepEqual(safeReport({...base,validation:{...validation,cmd:'local',path:'private'}}).validation,validation);
  for(const bad of [{failed:8},{repeatCandidates:8},{referenceMs:1},{repeatMs:0},{reused:0},{unverified:-1}]){
    assert.throws(()=>safeReport({...base,validation:{...validation,...bad}}));
  }
});
test('two 15-minute windows split a wait and count repeated delivery once',()=>{
  const done=t=>({...event('b',t,null,null,'done'),photo:'20261222-103-35'});
  const events=[event('a',0,'build'),event('a',12,'test','retry'),event('a',19,'design'),
    event('b',0,'survey'),done(7),done(11)];
  const pauses=[{role:'a',start:at(14),end:at(16)}];
  const report=safeReport(account(events,pauses,from,at(30)));
  const {a,b}=report.stations;
  assert.equal(b.done,1);
  assert.deepEqual(a.prior,{elapsed:900000,wait:60000,unknown:0,retry:120000,repeat:0});
  assert.deepEqual(a.recent,{elapsed:900000,wait:60000,unknown:0,retry:180000,repeat:0});
  assert.equal(b.recent.elapsed,0);
  assert.equal(account(events,pauses,from,at(29)).stations.a.recent,undefined);
  a.recent.wait++;
  assert.throws(()=>safeReport(report));
});
test('per-PC timelines split across midnight and overlapping approvals are charged once',()=>{
  const events=[event('a',4,'test','control'),event('b',0,'build'),event('a',0,'survey'),
    event('a',2,'design'),event('a',2,'design'),event('b',3,'test','retry'),
    event('b',5,null,null,'done'),event('b',5,null,null,'done')];
  const waits=[[.5,1],[.75,2],[2,3.5]].map(([a,b])=>({role:'b',start:at(a),end:at(b)}));
  const {stations:{a,b},hours}=safeReport(account(events,waits,from,at(6)));
  assert.equal(a.elapsed,360000);assert.equal(a.reasons.control,120000);
  assert.equal(b.elapsed,300000);assert.equal(b.reasons.retry,90000);
  assert.equal(b.totals.wait,180000);assert.equal(b.done,1);
  assert.equal(hours[at(1)].survey,60000);
});
test('silence past fifteen minutes cannot turn into productive time',()=>{
  const events=[event('a',0,'test','change'),event('a',25,'test','repeat')];
  const {stations:{a,b}}=safeReport(account(events,[{role:'a',start:at(17),end:at(19)}],from,at(30)));
  assert.equal(a.totals.unknown,480000);assert.equal(a.reasons.repeat,300000);
  assert.equal(b.elapsed,0);
  assert.equal(classify('계측 도구 구현'),'tools');
  assert.equal(classify('원본 성능 및 충돌 검사'),'test');
});
test('evidence is a unique and time-bounded list without paths',()=>{
  const report=account([],[],from,at(2));
  const item={role:'a',kind:'survey',name:'80번 북측 난간',at:from};
  assert.equal(safeReport({...report,reuse:[item]}).reuse.length,1);
  for(const reuse of [[item,item],[{...item,at:at(3)}],[{...item,name:'C:/test'}]])
    assert.throws(()=>safeReport({...report,reuse}));
});
