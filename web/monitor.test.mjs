import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { once } from 'node:events';
import { makeFeed, createOrigin, normalize } from './server.mjs';

const row = { sha: 'b'.repeat(40), commit: {
  committer: { date: '2026-12-21T09:55:51Z', email: 'private' },
  message: 'Summary\nprivate' }, author: 'private' };

test('only a valid commit summary enters the feed', () => {
  assert.deepEqual(normalize([row]), [{sha: row.sha, title:'Summary', at:'2026-12-21T09:55:51.000Z'}]);
  assert.throws(() => normalize([{ ...row, sha:'invalid' }]));
  assert.throws(() => normalize([]));
});

test('independent refresh per branch, retained history after a failure and recovery', async () => {
  let round = 1;
  const feed = makeFeed(async (url, {headers}) => {
    if (round > 1) assert.equal(headers['if-none-match'], '"v1"');
    if (round === 2 && url.includes('work%2Fplaces')) throw Error('Offline');
    if (round === 3 && url.includes('work%2Fplaces')) return Response.json([]);
    return round === 1 ? Response.json([row], {headers:{etag:'"v1"'}}) : new Response(null, {status:304});
  });
  await feed.refresh();
  assert.deepEqual(Object.keys(feed.data), ['integration','a','b']);
  const last = feed.data.b.checked;
  for (round = 2; round <= 3; round++) {
    await feed.refresh();
    assert.equal(feed.data.a.ok, true);
    assert.equal(feed.data.b.ok, false);
    assert.equal(feed.data.b.checked, last);
    assert.equal(feed.data.b.commits[0].title, 'Summary');
  }
  await feed.refresh();
  assert.equal(feed.data.b.ok, true);
});

test('origin only serves the dashboard and sanitized data', async t => {
  const feed = makeFeed(async () => Response.json([row]));
  await feed.refresh();
  const server = createOrigin(feed).listen(0,'127.0.0.1');
  await once(server, 'listening');
  t.after(() => server.close());
  const origin = 'http://127.0.0.1:' + server.address().port;
  for (const path of ['/', '/style.css', '/street.svg', '/logo.svg', '/app.js', '/timings.json', '/status.json?t=1']) {
    const res = await fetch(origin + path);
    assert.equal(res.status, 200);
    assert.match(res.headers.get('content-security-policy'), /frame-ancestors 'none'/);
    if (path === '/') assert.match(res.headers.get('cache-control'), /no-transform, max-age=0/);
    else assert.equal(res.headers.get('cache-control'), 'no-store');
    assert.doesNotMatch(await res.text(), /private/);
  }
  for (const path of ['/server.mjs','/.git/config','/assets/dongtan.map','/public/','/..%2Fserver.mjs']) {
    assert.equal((await fetch(origin + path)).status, 404);
  }
  assert.equal((await fetch(origin + '/', {method:'POST'})).status, 405);
  assert.equal(await (await fetch(origin + '/', {method:'HEAD'})).text(), '');
});

test('public HTTP requests redirect to the fixed TLS host, HTTPS and local checks do not loop', async t => {
  const server = createOrigin({data:{}}).listen(0, '127.0.0.1');
  await once(server, 'listening');
  t.after(() => server.close());
  const origin = 'http://127.0.0.1:' + server.address().port;
  const request = proto => fetch(origin + '/status.json?check=1', {
    redirect: 'manual', headers: {'x-forwarded-proto': proto, 'x-forwarded-host': 'example.invalid'}
  });
  const res = await request('http');
  assert.equal(res.status, 308);
  assert.equal(res.headers.get('location'), 'https://dongtan.dove9999.com/status.json?check=1');
  assert.equal((await request('https')).status, 200);
  assert.equal((await fetch(origin + '/')).status, 200);
  assert.equal((await fetch(origin + '//example.invalid', {
    redirect: 'manual', headers: {'x-forwarded-proto': 'http'}
  })).status, 404);
});

test('the measurement series agrees with the published report', () => {
  const data = JSON.parse(readFileSync(new URL('public/timings.json',import.meta.url)));
  assert.equal(data.length, 63);
  assert.equal(new Set(data.map(r => r.route)).size, 7);
  assert.equal(Math.max(...data.map(r=>r.max)), 17.775);
  data.forEach((r,i) => {
    assert.equal(r.point, i%9+1);
    assert.ok(r.max >= r.p99 && r.p99 >= 16.5 && r.max < 18);
    assert.deepEqual(Object.keys(r), ['route','point','weather','light','p99','max']);
  });
});
