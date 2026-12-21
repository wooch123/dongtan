// A-only collector. Only recipient-encrypted boards from the project's comparison directory are accepted.
import { execFileSync } from 'node:child_process';
import { createCipheriv, randomBytes } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { get, home, keys, post } from './report.mjs';
import { hash, replaceFile } from './live.mjs';

const repo=fileURLToPath(new URL('..',import.meta.url));
const opt=JSON.parse(readFileSync(join(home,'collector.json'),'utf8'));
const verify=process.argv.includes('--check');
const local=process.argv.includes('--local');
const git=(...args)=>execFileSync('git.exe',args,{cwd:repo,windowsHide:true,timeout:45000,
  env:{...process.env,GIT_TERMINAL_PROMPT:'0',GCM_INTERACTIVE:'Never'},
  stdio:['ignore','pipe','pipe'],maxBuffer:25*1024*1024});
const lines=(...args)=>git(...args).toString().trim().split(/\r?\n/).filter(Boolean);
const root='docs/places/comparisons';
const leaf=/^docs\/places\/comparisons\/(20\d{6})\/([0-9a-z-]{1,50})\.png\.cms$/;
const repository='https://github.com/wooch123/dongtan.git';
function source() {
  if (local) return lines('rev-parse','origin/work/places')[0];
  const ref='refs/dongtan/monitor/places';
  git('fetch','--no-write-fetch-head','--no-tags','--no-recurse-submodules','--quiet',repository,'refs/heads/work/places:'+ref);
  return lines('rev-parse',ref)[0];
}
function describe(ref) {
  const docs=new Map();
  for (const hit of lines('grep','-l','-F','comparisons/20',ref,'--','docs/places/*.md')) {
    const path=hit.slice(ref.length+1);
    if (!/^docs\/places\/[\w-]+\.md$/.test(path)) continue;
    const md=git('show',ref+':'+path).toString();
    for (const match of md.matchAll(/comparisons\/(20\d{6})\/([0-9a-z-]+)\.png\.cms/g)) {
      const id=match[1]+'-'+match[2];
      const title=md.match(/^#\s+(.+)/m)?.[1].trim().slice(0,100);
      const view=/https:\/\/map\.naver\.com\/p\?p=[\w.,-]+/;
      const url=md.slice(match.index).match(view)?.[0] || md.match(view)?.[0];
      if (title) docs.set(id,{title,url});
    }
  }
  return docs;
}
function boards(ref) {
  const seen=new Set(), rows=[];
  let commit,at;
  for (const line of lines('log','--format=%H %cI','--name-only',ref,'--',root)) {
    if (/^[a-f0-9]{40} /.test(line)) { [commit,at]=line.split(' '); continue; }
    const m=line.match(leaf);
    if (!m || seen.has(line)) continue;
    seen.add(line);
    rows.push({id:m[1]+'-'+m[2],commit,at,line});
  }
  return rows;
}
function encrypt(row, key) {
  const cms=git('cat-file','blob',row.commit+':'+row.line);
  const clear=execFileSync(opt.openssl,['cms','-decrypt','-binary','-inform','DER','-recip',
    join(opt.receiver,'public.pem'),'-inkey',join(opt.receiver,'receiver.key')],{
    input:cms,timeout:30000,maxBuffer:24*1024*1024,windowsHide:true,stdio:['pipe','pipe','pipe']});
  if (clear.subarray(0,8).toString('hex')!=='89504e470d0a1a0a' ||
    clear.subarray(-8).toString('hex')!=='49454e44ae426082') throw Error('Not a board');
  const iv=randomBytes(12);
  const cipher=createCipheriv('aes-256-gcm',key,iv);
  cipher.setAAD(Buffer.from(row.id));
  const bytes=Buffer.concat([iv,cipher.update(clear),cipher.final(),cipher.getAuthTag()]);
  clear.fill(0);
  return bytes;
}
async function run() {
  const ref=source(), album=verify ? [] : await get('album');
  const index=new Map(album.map(x=>[x.id,x]));
  const state=join(home,'sync.json');
  if (!verify && !local) {
    try {
      const last=JSON.parse(readFileSync(state,'utf8'));
      if (last.ref===ref && last.count===album.length && last.ok) return;
    } catch { /* First pass. */ }
  }
  const rows=boards(ref), docs=describe(ref), key=Buffer.from(keys().album,'base64url');
  let sent=0, failed=0, dirty=false;
  const save=async()=>{
    const list=[...index.values()].sort((a,b)=>Date.parse(b.at)-Date.parse(a.at));
    await post('album',Buffer.from(JSON.stringify(list)));
    dirty=false;
  };
  for (const row of rows) {
    const {id,commit,at}=row;
    const title='거리뷰 비교 · '+id.slice(9).replaceAll('-',' / ');
    const meta={id,commit,at,title,...docs.get(id)};
    const prev=index.get(id);
    if (prev?.commit===commit) {
      if (meta.title!==prev.title || meta.url!==prev.url) { index.set(id,{...meta,blob:prev.blob}); dirty=true; }
      continue;
    }
    try {
      const bytes=encrypt(row,key), blob=hash(bytes);
      if (!verify) await post('photo/'+blob,bytes);
      index.set(id,{...meta,blob});
      dirty=true;
      sent++;
      if (!verify && (sent===1 || sent%4===0)) await save();
    } catch { failed++; console.error('Board failed:',id); }
  }
  if (!verify && dirty) await save();
  console.log('boards',rows.length,'processed',sent,'failed',failed,'named',docs.size);
  if (!verify) replaceFile(state,JSON.stringify({ref,count:index.size,ok:failed===0,at:new Date().toISOString()}));
  if (failed) throw Error('Some boards were not published');
}
async function collect(){
  try { await run(); }
  catch {
    console.error('Collection failed');
    if (!process.argv.includes('--watch')) process.exitCode=1;
  }
  if (process.argv.includes('--watch')) setTimeout(collect,60000);
}
await collect();
