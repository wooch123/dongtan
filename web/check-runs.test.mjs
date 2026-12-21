import test from 'node:test';
import assert from 'node:assert/strict';
import {summarizeChecks} from './check-runs.mjs';

const ok={key:'K1',product:'build',cmd:'walk north',hash:'log',path:'one',success:true,ms:123};
const ref={...ok,key:'K2',sourceKey:ok.key,ms:0};
test('separate routes and rebuilt products can share the same input set',()=>{
  const result=summarizeChecks([ok,{...ok,cmd:'walk south'},{...ok,product:'new'},ok]);
  assert.equal(result.executed,4);
  assert.equal(result.repeatCandidates,1);
  assert.equal(result.repeatMs,123);
});
test('failed first check or intervening failure requires a new measurement',()=>{
  const bad={...ok,success:false};
  const r=summarizeChecks([bad,ok,bad,ok]);
  assert.equal(r.failed,2);
  assert.equal(r.repeatCandidates,1);
  assert.equal(summarizeChecks([ok,bad,ref]).unverified,1);
});
test('only an earlier passing record with matching evidence can be reused',()=>{
  const copy={...ref,sourceKey:ref.key,key:'K3'};
  assert.equal(summarizeChecks([ref,ok,copy]).unverified,2);
  for(const key of ['sourceKey','product','cmd','path','hash']){
    const r=summarizeChecks([ok,{...ref,[key]:'different'}]);
    assert.equal(r.reused,0);
    assert.equal(r.unverified,1);
  }
  assert.equal(summarizeChecks([ok,{...ref,key:ok.key}]).unverified,1);
  assert.deepEqual(summarizeChecks([ok,ref,copy]),{executed:1,failed:0,repeatCandidates:0,
    repeatMs:0,reused:2,referenceMs:246,unverified:0});
});
test('empty evidence and invalid elapsed times never count as a prior pass',()=>{
  const bad={...ok,hash:''};
  assert.equal(summarizeChecks([bad,ok]).repeatCandidates,0);
  assert.equal(summarizeChecks([bad]).unverified,1);
  for(const ms of [Number.NaN,null,-1,.5])assert.throws(()=>summarizeChecks([{...ok,ms}]));
});
test('duplicate receipts and references back to a passing key give no extra credit',()=>{
  const back={...ref,key:ok.key,sourceKey:ref.key};
  const r=summarizeChecks([ok,ref,ref,back,ok]);
  assert.deepEqual(r,{executed:2,failed:0,repeatCandidates:1,repeatMs:123,
    reused:1,referenceMs:123,unverified:2});
});
test('a reference claiming time cannot seed another result',()=>{
  const r=summarizeChecks([ok,{...ref,ms:7},{...ref,key:'K3',sourceKey:ref.key}]);
  assert.equal(r.executed,1);
  assert.equal(r.reused,0);
  assert.equal(r.unverified,2);
});
