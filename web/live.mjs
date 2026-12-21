import { createHash, createPublicKey, verify, randomUUID } from 'node:crypto';
import { readFileSync, writeFileSync, renameSync, existsSync, unlinkSync } from 'node:fs';
import { join } from 'node:path';
import { safeReport } from './effort.mjs';

export const hash = bytes => createHash('sha256').update(bytes).digest('hex');
export const proof = (name, time, digest) => Buffer.from(['dongtan-v1', name, time, digest].join('\n'));
export function replaceFile(path, bytes) {
  const temp = path + '.' + randomUUID() + '.tmp';
  writeFileSync(temp, bytes, {flag:'wx'});
  try { renameSync(temp, path); } finally { if (existsSync(temp)) unlinkSync(temp); }
}
const text = (v, max) => typeof v === 'string' && v.trim().length > 0 && v.length <= max &&
  !/[\u0000-\u001f\u202a-\u202e\u2066-\u2069]/.test(v);
const iso = val => typeof val === 'string' && Number.isFinite(Date.parse(val));
export function verification(input) {
  const {code,report,at,board,doors,drives,objects,routes}=input;
  const count=n=>Number.isSafeInteger(n)&&n>0&&n<=10000000;
  const measurement=n=>Number.isFinite(n)&&n>0&&n<60000;
  if(![code,report].every(s=>typeof s==='string'&&/^[a-f0-9]{40}$/.test(s))||
     !iso(at)||!validId(board)||input.failures!==0||![doors,drives,objects].every(count)||
     !Array.isArray(routes)||!routes.length||routes.length>16)throw Error('Report');
  const seen=new Set();
  const checks=routes.map(({name,frames,fps,p99,max,over25})=>{
    if(!text(name,36)||!/^[가-힣a-zA-Z0-9 ·()-]+$/.test(name)||seen.has(name)||!count(frames)||
       ![fps,p99,max].every(measurement)||p99>max||!Number.isSafeInteger(over25)||over25<0||over25>frames||
       (over25===0)!==(max<=25))throw Error('Timing');
    seen.add(name);
    return {name,frames,fps,p99,max,over25};
  });
  return {code,report,at:new Date(at).toISOString(),board,doors,drives,objects,failures:0,routes:checks};
}
export function task(input) {
  const { title, stages, done, state, updated, photo } = input;
  if (!text(title, 84) || !Array.isArray(stages) || !stages.length || stages.length > 20 ||
    !stages.every(label => text(label, 50)) || !Number.isInteger(done) || done < 0 || done > stages.length ||
    !['running','paused','done'].includes(state) || (state === 'done') !== (done === stages.length) ||
    !iso(updated) || (photo != null && !validId(photo))) throw Error('Invalid task');
  return {title, stages, done, state, updated, photo};
}
const validId = v => typeof v === 'string' && /^20\d{6}-[\da-z-]{1,50}$/.test(v);
const hex64 = v => typeof v === 'string' && /^[a-f0-9]{64}$/.test(v);
function catalog(items, dir) {
  if (!Array.isArray(items) || !items.length || items.length > 1000 || new Set(items.map(x=>x.id)).size !== items.length) throw Error('Invalid list');
  return items.map(({id,title,at,blob,commit,url}) => {
    if (!validId(id) || !text(title,110) || !iso(at) || !hex64(blob) ||
        !existsSync(join(dir,blob+'.bin')) || !/^[a-f0-9]{40}$/.test(commit) ||
        (url && !/^https:\/\/map\.naver\.com\/p\?p=[\w.,-]{1,180}$/.test(url))) throw Error('Invalid picture');
    return {id,title,at,blob,commit,url};
  });
}

async function readBody(req, limit) {
  const length = Number(req.headers['content-length']);
  if (req.headers['content-length'] !== undefined && !(length > 0 && length <= limit)) throw Error('Invalid length');
  const parts = [];
  let size = 0;
  for await (const part of req) {
    size += part.length;
    if (size > limit) throw Error('Too large');
    parts.push(part);
  }
  if (!size || (Number.isFinite(length) && length !== size)) throw Error('Incomplete');
  return Buffer.concat(parts);
}
const codePattern = /^[a-f0-9]{16}$/;
export function makeLive(dir, publisher) {
  const pending = new Map();
  const key = createPublicKey({key:Buffer.from(publisher, 'base64url'), format:'der', type:'spki'});
  const path = name => join(dir, name);
  const read = (name, fallback) => {
    try { return JSON.parse(readFileSync(path(name),'utf8')); } catch { return fallback; }
  };
  const readTask = role => {
    try { return task(read(role + '.json', null)); } catch { return null; }
  };
  const sweep = () => {
    for (const [code, item] of pending) if (Date.now() > item.expires) pending.delete(code);
  };
  return async function live(req, route, send) {
    const json = value => send(200, 'application/json', JSON.stringify(value));
    const fail = status => send(status, 'text/plain', 'Unavailable');
    const get = ['GET','HEAD'].includes(req.method);
    const name = route.slice('/live/'.length);
    try {
      if (get && name === 'now') {
        const album = read('album.json', []);
        return json({time:new Date().toISOString(), a:readTask('a'), b:readTask('b'),
          count:album.length, revision:hash(JSON.stringify(album))});
      }
      if (get && name === 'album') return json(read('album.json', []));
      if (get && name === 'effort') return json(read('effort.json', null));
      if (get && name === 'verified') return json(read('verified.json', null));
      if (get && name.startsWith('photo/') && hex64(name.slice(6))) {
        const blob = name.slice(6);
        if (!read('album.json', []).some(item=>item.blob === blob)) return fail(404);
        return send(200,'application/octet-stream',readFileSync(path(blob+'.bin')));
      }
      // Registration stores only a public browser key, transiently. It grants no access.
      if (req.method === 'POST' && name === 'pair') {
        sweep();
        if (pending.size >= 100) return fail(429);
        const spki = await readBody(req, 512);
        const pub = createPublicKey({key:spki, type:'spki', format:'der'});
        if (pub.asymmetricKeyType !== 'rsa' || pub.asymmetricKeyDetails.modulusLength !== 2048) return fail(400);
        const code = hash(spki).slice(0,16);
        pending.set(code, {spki:spki.toString('base64url'),expires:Date.now()+600000});
        return json({code});
      }
      if (get && name.startsWith('pair/') && codePattern.test(name.slice(5))) {
        sweep();
        const record = pending.get(name.slice(5));
        return record ? json(record) : fail(404);
      }
      if (get && name.startsWith('key/') && codePattern.test(name.slice(4))) {
        const file = path(name.slice(4)+'.wrapped');
        return json({wrapped:existsSync(file) ? readFileSync(file,'base64') : null});
      }
      const image = name.startsWith('photo/') && hex64(name.slice(6));
      const grant = name.startsWith('key/') && codePattern.test(name.slice(4));
      if (req.method !== 'POST' || !(image || grant || ['a','album','effort','verified'].includes(name))) return fail(404);
      const { 'x-dt-time':time, 'x-dt-digest':digest, 'x-dt-signature':sig } = req.headers;
      if (!/^\d{13}$/.test(time) || Math.abs(Date.now()-Number(time))>120000 || !hex64(digest) ||
          !sig || !verify(null,proof(name,time,digest),key,Buffer.from(sig,'base64url'))) return fail(403);
      const bytes = await readBody(req, image ? 24*1024*1024 : (name==='album' ? 512*1024 : name==='effort' ? 64*1024 : 8192));
      if (hash(bytes)!==digest) return fail(400);
      if (name==='verified') {
        const value=verification(JSON.parse(bytes));
        const prev=read('verified.json',null);
        if (prev && Date.parse(prev.at)>=Date.parse(value.at))return fail(409);
        replaceFile(path('verified.json'),JSON.stringify(value));
      } else if (name==='effort') {
        const value=safeReport(JSON.parse(bytes));
        if ((read('effort.json',null)?.until||0)>=value.until) return fail(409);
        replaceFile(path('effort.json'),JSON.stringify(value));
      } else if (image) {
        if (digest !== name.slice(6) || bytes.length < 32) return fail(400);
        if (!existsSync(path(digest+'.bin'))) replaceFile(path(digest+'.bin'),bytes);
      } else if (grant) {
        sweep();
        const code = name.slice(4);
        if (bytes.length !== 256 || !pending.has(code)) return fail(409);
        replaceFile(path(code+'.wrapped'),bytes);
        pending.delete(code);
      } else {
        const value = JSON.parse(bytes);
        const file = name+'.json';
        const old = read(file,null);
        if (name==='a' && old && Date.parse(old.updated) >= Date.parse(value.updated)) return fail(409);
        if (name==='album' && old?.some(item=>!value.some(v=>v.id===item.id))) return fail(409);
        replaceFile(path(file),JSON.stringify(name==='a' ? task(value) : catalog(value,dir)));
      }
      return json({ok:true});
    } catch { return fail(400); }
  };
}
