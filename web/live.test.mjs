import test from 'node:test';
import assert from 'node:assert/strict';
import { once } from 'node:events';
import { mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { generateKeyPairSync, sign, publicEncrypt, randomBytes, webcrypto } from 'node:crypto';
import { createOrigin } from './server.mjs';
import { makeLive, hash, proof, task, replaceFile } from './live.mjs';
import { transition } from './report.mjs';

const sample={title:'배수로',stages:['조사','구현','검증'],done:1,state:'running',updated:'2026-12-21T12:10:00Z'};
async function fixture(t) {
  const dir=mkdtempSync(join(tmpdir(),'dt-live-'));
  const keys=generateKeyPairSync('ed25519');
  const pub=keys.publicKey.export({format:'der',type:'spki'}).toString('base64url');
  const server=createOrigin({data:{}},makeLive(dir,pub)).listen(0,'127.0.0.1');
  await once(server,'listening');
  t.after(()=>{server.close();rmSync(dir,{force:true,recursive:true});});
  const req=(path,options)=>fetch('http://127.0.0.1:'+server.address().port+'/live/'+path,options);
  const send=(name,body,offset=0)=>{
    const ts=String(Date.now()+offset), digest=hash(body);
    const sig=sign(null,proof(name,ts,digest),keys.privateKey).toString('base64url');
    return req(name,{method:'POST',body,headers:{'x-dt-time':ts,'x-dt-digest':digest,'x-dt-signature':sig}});
  };
  return {dir,req,send};
}
test('task percentage comes only from completed milestones',()=>{
  const v=transition(null,'start',['차고','조사','구현','검증']);
  assert.equal(v.done,0);
  const step=transition(v,'step',['2']);
  assert.equal(transition(step,'start',['차고','조사','구현','검증']),step);
  const done=transition(step,'finish',['20261221-80-32']);
  assert.equal(transition(done,'finish',['20261221-80-32']),done);
  assert.equal(transition(step,'pause',[]).state,'paused');
  assert.throws(()=>transition(step,'step',['1']));
  assert.throws(()=>transition(step,'step',['3']));
  assert.throws(()=>task({...sample,state:'done'}));
  assert.equal(transition(step,'finish',['20261221-80-32']).done,3);
  assert.throws(()=>transition(step,'finish',['../file']));
});
test('live state includes updates on both workstations, rejects stale and unsigned publication',async t=>{
  const {dir,req,send}=await fixture(t);
  writeFileSync(join(dir,'b.json'),JSON.stringify({...sample,extra:'hidden'}));
  const body=JSON.stringify(sample);
  assert.equal((await req('a',{method:'POST',body})).status,403);
  assert.equal((await send('a',body,-180000)).status,403);
  assert.equal((await send('a',body)).status,200);
  assert.equal((await send('a',body)).status,409);
  assert.equal((await send('b',body)).status,404);
  const before=await (await req('now')).json();
  assert.equal(before.a.done,1);
  assert.equal(before.b.extra,undefined);
  replaceFile(join(dir,'b.json'),JSON.stringify({...sample,done:2}));
  const after=await (await req('now')).json();
  assert.equal(after.b.done,2);
  assert.equal(after.a.done,1);
  assert.equal((await req('now',{headers:{'x-forwarded-proto':'http'}})).status,403);
});
test('only a signed, newer, consistent set of totals can replace effort',async t=>{
  const {req,send}=await fixture(t);
  const {account}=await import('./effort.mjs');
  const from=Date.parse(sample.updated);
  const value=account([{role:'a',...sample}],[],from,from+3000);
  const body=JSON.stringify({...value,private:'discard this'});
  assert.equal((await req('effort',{method:'POST',body})).status,403);
  assert.equal((await send('effort',body)).status,200);
  assert.equal((await send('effort',body)).status,409);
  value.stations.a.elapsed++;
  assert.equal((await send('effort',JSON.stringify(value))).status,400);
  const totals=await (await req('effort')).json();
  assert.equal(totals.private,undefined);
  assert.equal(totals.stations.a.elapsed,3000);
});
test('signed verification must identify a passing build, its report and valid frame measurements',async t=>{
  const {req,send}=await fixture(t);
  const value={code:'b'.repeat(40),report:'c'.repeat(40),at:sample.updated,board:'20261222-80-33',
    doors:1035,drives:50,objects:308,failures:0,
    routes:[{name:'식당 근접',frames:5400,fps:60,p99:16.7,max:17.1,over25:0}]};
  const body=JSON.stringify(value);
  assert.equal(await (await req('verified')).json(),null);
  assert.equal((await req('verified',{method:'POST',body})).status,403);
  assert.equal((await send('verified',JSON.stringify({...value,failures:1}))).status,400);
  assert.equal((await send('verified',JSON.stringify({...value,routes:value.routes.concat(value.routes)}))).status,400);
  assert.equal((await send('verified',body)).status,200);
  assert.equal((await send('verified',body)).status,409);
  assert.equal((await (await req('verified')).json()).code,value.code);
});
test('gallery exposes only indexed encrypted bytes and excludes local storage paths',async t=>{
  const {req,send}=await fixture(t);
  const data=randomBytes(192), blob=hash(data);
  const list=[{id:'20261221-80-32',title:'보도',commit:'b'.repeat(40),at:sample.updated,blob}];
  assert.equal((await send('album',JSON.stringify(list))).status,400);
  assert.equal((await send('photo/'+blob,data)).status,200);
  assert.equal((await req('photo/'+blob)).status,404);
  assert.equal((await send('album',JSON.stringify([{...list[0],url:'https://example.org'}]))).status,400);
  assert.equal((await send('album',JSON.stringify(list))).status,200);
  assert.deepEqual(await (await req('album')).json(),list);
  assert.equal((await (await req('now')).json()).count,1);
  assert.deepEqual(Buffer.from(await (await req('photo/'+blob)).arrayBuffer()),data);
  assert.equal((await req('publisher.txt')).status,404);
  assert.equal((await req('photo/..%2Fpublisher.txt')).status,404);
});
test('device approval delivers a wrapped album key to the intended browser',async t=>{
  const {req,send}=await fixture(t);
  const subtle=webcrypto.subtle;
  const browser=await subtle.generateKey({name:'RSA-OAEP',modulusLength:2048,publicExponent:new Uint8Array([1,0,1]),hash:'SHA-256'},false,['wrapKey','unwrapKey']);
  const pub=Buffer.from(await subtle.exportKey('spki',browser.publicKey));
  const code=hash(pub).slice(0,16);
  assert.equal((await (await req('pair',{method:'POST',body:pub})).json()).code,code);
  assert.deepEqual(await (await req('key/'+code)).json(),{wrapped:null});
  const pair=await (await req('pair/'+code)).json();
  const album=randomBytes(32);
  const wrapped=publicEncrypt({key:Buffer.from(pair.spki,'base64url'),type:'spki',format:'der',oaepHash:'sha256'},album);
  assert.equal((await send('key/'+code,wrapped)).status,200);
  assert.equal((await req('pair/'+code)).status,404);
  const result=await (await req('key/'+code)).json();
  const key=await subtle.unwrapKey('raw',Buffer.from(result.wrapped,'base64'),browser.privateKey,'RSA-OAEP',{name:'AES-GCM'},false,['decrypt']);
  assert.equal(key.extractable,false);
  const expected=await subtle.importKey('raw',album,'AES-GCM',false,['encrypt']);
  const params={name:'AES-GCM',iv:randomBytes(12),additionalData:Buffer.from('20261221-80-32')};
  const sealed=await subtle.encrypt(params,expected,Buffer.from('comparison'));
  assert.equal(Buffer.from(await subtle.decrypt(params,key,sealed)).toString(),'comparison');
});
