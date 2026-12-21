// Run on the assigned workstation. Only explicit task text is ever reported.
import { readFileSync, existsSync } from 'node:fs';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { join, resolve } from 'node:path';
import { sign, publicEncrypt } from 'node:crypto';
import { hash, proof, replaceFile, task } from './live.mjs';

const endpoint = 'https://dongtan.dove9999.com/live/';
export const home = join(process.env.LOCALAPPDATA || '.', 'DongtanMonitor');
export const keys = () => JSON.parse(readFileSync(join(home,'publisher.json'),'utf8'));
export async function get(name) {
  const r = await fetch(endpoint+name, {signal:AbortSignal.timeout(12000),redirect:'error'});
  if (!r.ok) throw Error('Read failed: '+r.status);
  return r.json();
}
export async function post(name, body) {
  const time=String(Date.now()), digest=hash(body);
  const signature=sign(null,proof(name,time,digest),keys().privateKey).toString('base64url');
  const r=await fetch(endpoint+name, {method:'POST',redirect:'error',body,signal:AbortSignal.timeout(60000),
    headers:{'x-dt-time':time,'x-dt-digest':digest,'x-dt-signature':signature,'content-type':'application/octet-stream'}});
  if (!r.ok || (await r.json()).ok !== true) throw Error('Publish '+name+' failed: '+r.status);
}
async function approve(code) {
  if (!/^[a-f0-9]{16}$/.test(code)) throw Error('Enter the 16 character device code');
  const pair = await get('pair/'+code);
  const pub = Buffer.from(pair.spki,'base64url');
  if (hash(pub).slice(0,16)!==code) throw Error('Wrong device');
  await post('key/'+code,publicEncrypt({key:pub,format:'der',type:'spki',oaepHash:'sha256'},
    Buffer.from(keys().album,'base64url')));
  console.log('Browser approved');
}

// An item queued behind the other workstation may have independent
// follow-up work. Keep the milestone and the public completion count.
const focusSeparator=' · 병행 ';
const plan=stages=>stages.map(s=>s.split(focusSeparator,1)[0]);
export function transition(prev, action, args) {
  const updated = new Date().toISOString();
  if (action === 'start') {
    const [title,...stages] = args;
    if(prev&&prev.state!=='done'&&title===prev.title&&JSON.stringify(plan(prev.stages))===JSON.stringify(stages))
      return prev;
    return task({title,stages,done:0,state:'running',updated});
  }
  if (!prev) throw Error('Start a task first');
  const data = {...prev,updated};
  if (action==='focus') {
    if(prev.state!=='running'||args.length>1||args.length && (!args[0].trim()||args[0].includes(focusSeparator)))
      throw Error('Give one activity during a running task, or omit to clear');
    data.stages=plan(prev.stages);
    if(args.length)data.stages[prev.done]+=focusSeparator+args[0];
    if(data.stages[prev.done]===prev.stages[prev.done])return prev;
    return task(data);
  }
  if(action==='finish'||action==='step'&&Number(args[0])>prev.done)data.stages=plan(prev.stages);
  if (action === 'step') {
    const n=Number(args[0]);
    if (!Number.isInteger(n) || n<prev.done || n>=prev.stages.length) throw Error('Use finish for the final step');
    data.done=n;
    data.state='running';
  } else if (action === 'pause') data.state='paused';
  else if (action === 'finish') {
    if(prev.state==='done'&&prev.photo===args[0])return prev;
    data.done=data.stages.length;
    data.state='done';
    data.photo=args[0];
  } else if (action!=='touch') throw Error('Use start, focus, step, pause, touch or finish');
  return task(data);
}
async function main([role,action,...args]) {
  if (role==='approve') return approve(action);
  if (!['a','b'].includes(role)) throw Error('Expected a or b');
  const dir=role==='a' ? home : resolve(process.env.DONGTAN_STATE || fileURLToPath(new URL('../../data',import.meta.url)));
  const path=join(dir,role+'.json');
  const prev=existsSync(path) ? JSON.parse(readFileSync(path,'utf8')) : null;
  const state=transition(prev,action,args);
  if(state===prev){
    console.log(role,'unchanged',state.state,state.done+'/'+state.stages.length,state.updated);
    return;
  }
  const bytes=JSON.stringify(state);
  if (role==='a') await post('a',Buffer.from(bytes));
  replaceFile(path,bytes);
  console.log(role, state.state, state.done+'/'+state.stages.length, state.updated);
}
if (process.argv[1] && pathToFileURL(process.argv[1]).href === import.meta.url) {
  main(process.argv.slice(2)).catch(e=>{console.error(e.message);process.exitCode=1;});
}
