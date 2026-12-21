// Read-only loopback origin for the Dongtan Cloudflare Tunnel. Node 22+.
import { createServer } from 'node:http';
import { existsSync, readFileSync } from 'node:fs';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { resolve, join } from 'node:path';
import { makeLive } from './live.mjs';

const branches = { integration: 'codex/integration-materials', a: 'work/mobility', b: 'work/places' };
const types = {
  'index.html': 'text/html', 'style.css': 'text/css', 'app.js': 'text/javascript',
  'street.svg': 'image/svg+xml', 'logo.svg': 'image/svg+xml', 'timings.json': 'application/json',
  'progress.js':'text/javascript', 'progress.css':'text/css',
  'effort.js':'text/javascript', 'effort.css':'text/css'
};
const files = new Map(Object.entries(types).map(([name, type]) =>
  ['/' + name, [type, readFileSync(new URL('public/' + name, import.meta.url))]]));
files.set('/', files.get('/index.html'));

export function normalize(rows) {
  if (!Array.isArray(rows) || !rows.length) throw Error('Missing commits');
  return rows.slice(0, 3).map(({ sha, commit }) => {
    if (!/^[0-9a-f]{40}$/.test(sha) || typeof commit.message !== 'string') throw Error('Invalid commit');
    return { sha, at: new Date(commit.committer.date).toISOString(),
      title: commit.message.split(/[\r\n]/, 1)[0].replace(/[\u0000-\u001f\u202a-\u202e\u2066-\u2069]/g, '').slice(0, 148) };
  });
}

// Request rates are independent of page views. Never fetch a URL supplied by the client.
export function makeFeed(get = fetch) {
  const data = {}, tags = {};
  async function refresh() {
    for (const [key, branch] of Object.entries(branches)) {
      const headers = { 'user-agent': 'DongtanPlus-status', accept: 'application/vnd.github+json' };
      if (tags[key]) headers['if-none-match'] = tags[key];
      try {
        const url = 'https://api.github.com/repos/wooch123/dongtan/commits?per_page=3&sha=' + encodeURIComponent(branch);
        const response = await get(url, { signal: AbortSignal.timeout(9000), headers, redirect: 'error' });
        if (response.status !== 304) {
          if (!response.ok) throw Error('Upstream unavailable');
          const commits = normalize(await response.json());
          data[key] = { commits };
          tags[key] = response.headers.get('etag');
        }
        data[key].checked = new Date().toISOString();
        data[key].ok = true;
      } catch {
        data[key] = { ...data[key], ok: false };
      }
    }
  }
  return { refresh, data };
}

export function createOrigin(feed, live) {
  return createServer({ requestTimeout: 60000, headersTimeout: 10000 }, (req, res) => {
    const send = (status, type, body) => {
      res.writeHead(status, {
        'Content-Type': type === 'application/octet-stream' ? type : type + '; charset=utf-8',
        'Cache-Control': type === 'text/html' ? 'public, no-transform, max-age=0, must-revalidate' : 'no-store',
        'Content-Security-Policy': "default-src 'none'; script-src 'self'; style-src 'self'; connect-src 'self'; img-src 'self' blob:; frame-ancestors 'none'; form-action 'none'; base-uri 'none'",
        'Referrer-Policy': 'no-referrer', 'X-Content-Type-Options': 'nosniff',
        'X-Frame-Options': 'DENY', 'Permissions-Policy': 'camera=(), microphone=(), geolocation=()'
      });
      res.end(req.method === 'HEAD' ? undefined : body);
    };
    const path = req.url.split('?', 1)[0];
    if (live && path.startsWith('/live/')) {
      if (req.headers['x-forwarded-proto'] === 'http') return send(403,'text/plain','Use HTTPS');
      return live(req,path,send);
    }
    if (!['GET', 'HEAD'].includes(req.method)) {
      res.setHeader('Allow', 'GET, HEAD');
      return send(405, 'text/plain', 'Method not allowed');
    }
    // The tunnel supplies the external protocol. Never reflect a Host header in a redirect.
    if (req.headers['x-forwarded-proto'] === 'http' && (files.has(path) || path === '/status.json')) {
      res.setHeader('Location', 'https://dongtan.dove9999.com' + req.url);
      return send(308, 'text/plain', 'Use HTTPS');
    }
    if (path === '/status.json') return send(200, 'application/json', JSON.stringify(feed.data));
    if (!files.has(path)) return send(404, 'text/plain', 'Not found');
    send(200, ...files.get(path));
  });
}

if (process.argv[1] && pathToFileURL(process.argv[1]).href === import.meta.url) {
  const feed = makeFeed();
  const dir = resolve(process.env.DONGTAN_STATE || fileURLToPath(new URL('../../data',import.meta.url)));
  const pub = join(dir,'publisher.txt');
  const live = existsSync(pub) ? makeLive(dir,readFileSync(pub,'utf8').trim()) : undefined;
  const server = createOrigin(feed,live);
  server.listen(18731, '127.0.0.1', () => {
    console.log('Dongtan monitor on loopback port 18731');
    feed.refresh();
    setInterval(feed.refresh, 300_000);
  });
}
