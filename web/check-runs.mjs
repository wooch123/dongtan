// Offline audit of a validation ledger. The key identifies the input set,
// product the build, and cmd the exact check including its route and flags.
// Only local totals leave this function. It never executes ledger commands.
import { readFileSync } from 'node:fs';
import { pathToFileURL } from 'node:url';

export function summarizeChecks(rows) {
  const latest = new Map();
  const result = { executed:0, failed:0, repeatCandidates:0, repeatMs:0, reused:0,
    referenceMs:0, unverified:0 };
  const id = (key,row) => JSON.stringify([key,row.product,row.cmd]);
  const has = value => typeof value === 'string' && value.trim().length > 0;
  for (const row of rows) {
    if (!row || !has(row.key) || !has(row.cmd) || !Number.isSafeInteger(row.ms) ||
        row.ms < 0 || typeof row.success !== 'boolean') throw Error('Malformed validation row');
    const name = id(row.key,row);
    const evidence = has(row.product) && has(row.hash) && has(row.path);
    // A resumed writer may send a reference twice or point back to the
    // original run. Neither is a new reuse. Keep the valid source so
    // a later execution is still flagged as a potential duplicate.
    if ((!row.ms && latest.has(name)) || (row.ms && Object.hasOwn(row,'sourceKey'))) {
      result.unverified++;
      continue;
    }
    if (!row.ms) {
      // Use an earlier successful recording of the same command and build.
      // References may be chained. A chain cannot vouch for its own start.
      const prev = latest.get(id(row.sourceKey,row));
      if (row.success && evidence && has(row.sourceKey) && row.key !== row.sourceKey &&
          prev && row.hash === prev.hash && row.path === prev.path) {
        result.reused++;
        result.referenceMs += prev.ms;
        latest.set(name,prev);
      } else {
        result.unverified++;
        latest.delete(name);
      }
      continue;
    }
    result.executed++;
    if (latest.has(name)) {
      result.repeatCandidates++;
      result.repeatMs += row.ms;
    }
    if (!row.success) result.failed++;
    else if (!evidence) result.unverified++;
    if (row.success && evidence) latest.set(name,row);
    else latest.delete(name);
  }
  return result;
}

if (process.argv[1] && pathToFileURL(process.argv[1]).href === import.meta.url) {
  try {
    if (process.argv.length !== 3) throw Error();
    const source = readFileSync(process.argv[2],'utf8').replace(/^\uFEFF/,'');
    const result = summarizeChecks(source.split(/\r?\n/).filter(s=>s.trim()).map(s=>JSON.parse(s)));
    console.log(JSON.stringify(result));
    if (result.unverified) process.exitCode=2;
  } catch {
    console.error('Expected a local validation ledger in NDJSON format');
    process.exitCode=1;
  }
}
