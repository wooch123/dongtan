const $ = selector => document.querySelector(selector);
const repo = 'https://github.com/wooch123/dongtan/commit/';
let version = '544d9c7c32940946bd5cab29278a1168d0f0426d';
function showVerified(v) {
  if(!v || version===v.report)return;
  const link=document.createElement('a');
  link.href='https://github.com/wooch123/dongtan/blob/'+v.report+'/docs/mobility/INTEGRATION-1222.md';
  link.textContent=v.report.slice(0,7)+' ↗';
  const time=new Date(v.at).toLocaleString('ko-KR',{timeZone:'Asia/Seoul',hourCycle:'h23'});
  $('#reportLink').replaceChildren('검증 보고서  ',link,' · '+time+' KST');
  $('#codeLink').textContent='검사한 코드 '+v.code.slice(0,7)+' ↗';
  $('#codeLink').href=repo+v.code;
  $('#collision').textContent='출입문 '+v.doors.toLocaleString('ko-KR')+'곳 · 진입부 '+v.drives+
    '곳 · 상호작용 물건 '+v.objects+'개 · 검사 범위 내 충돌 오류 0건';
  $('#passes').replaceChildren(...v.routes.map(row=>{
    const tr=document.createElement('tr');
    for(const n of [row.name,row.frames.toLocaleString('ko-KR'),row.fps.toFixed(4),row.p99+' ms',row.max+' ms',row.over25+'회']){
      const td=document.createElement('td');td.textContent=n;tr.append(td);
    }
    return tr;
  }));
  version=v.report;
  $('#verified').hidden=false;
}
const labels = {
  '544d9c7': '씨엘호텔 난간과 원본 지도 7개 경로 측정 결과 기록',
  'be98f36': '건물 설비와 계절별 현장 대조 자료 통합',
  'f5c3b41': '씨엘호텔 옆 식당 설비와 보행 동선 확인',
  'bbbec59': '수거함 바퀴가 움직일 때 뚜껑이 흔들리도록 구현',
  'e166e37': '포장재가 들리는 움직임과 골판지의 찢긴 단면 표현',
  '3a1f659': '두 차고 배수로 위치와 아스팔트 경계 조정',
  'b257bc5': '차고와 식당 앞 비교 자료 전달',
  '340ccf4': '식당 앞 세로 메뉴판 3장과 목재 난간 배치'
};
const format = new Intl.DateTimeFormat('ko-KR', {
  timeZone: 'Asia/Seoul', month: '2-digit', day: '2-digit', hour: '2-digit',
  minute: '2-digit', hourCycle: 'h23'
});
const stamp = time => format.format(new Date(time));
const node = (tag, text) => {
  const item = document.createElement(tag);
  item.textContent = text;
  return item;
};
let status = {}, branch = 'integration';
function renderHistory() {
  const view = $('#history');
  view.replaceChildren();
  const feed = status[branch];
  for (const {sha, at, title} of feed?.commits ?? []) {
    const link = node('a', '');
    link.href = repo + sha;
    link.title = title;
    const id = sha.slice(0, 7);
    const meta = node('small', '');
    meta.append(node('code', id), stamp(at) + ' KST');
    link.append(node('b', labels[id] || title || id), meta);
    view.append(link);
  }
  if (!view.childElementCount) view.textContent = '기록을 아직 가져오지 못했습니다.';
  $('#checked').textContent = feed?.checked ? '최근 조회 ' + stamp(feed.checked) + ' KST · 5분마다 갱신' : 'GitHub 동기화 대기 중';
}

for (const tab of document.querySelectorAll('#branches button')) {
  tab.onclick = () => {
    $('#branches [aria-pressed=true]').setAttribute('aria-pressed', 'false');
    tab.setAttribute('aria-pressed', 'true');
    branch = tab.dataset.id;
    renderHistory();
  };
}
async function readJSON(path) {
  const response = await fetch(path, {cache:'no-store', signal: AbortSignal.timeout(10000)});
  if (!response.ok) throw Error('Fetch failed');
  return response.json();
}
async function update() {
  const button = $('#refresh');
  if (button.disabled) return;
  button.disabled = true;
  let connected = true;
  const [feed,checked]=await Promise.allSettled([readJSON('/status.json'),readJSON('/live/verified')]);
  if(feed.status==='fulfilled')status=feed.value;
  else connected=false;
  if(checked.status==='fulfilled')showVerified(checked.value);
  const current = key => connected && status[key]?.ok &&
    Date.now() - Date.parse(status[key].checked) < 7 * 60000;
  const online = ['integration', 'a', 'b'].every(current);
  $('#sync').classList.toggle('online', online);
  $('#sync').textContent = online ? '자동 갱신 중' : '갱신 지연';
  $('#alert').hidden = online;
  $('#alert').textContent = '일부 변경 기록이 지연되고 있습니다. 마지막 조회 시각을 확인해 주세요.';
  const sha = status.integration?.commits?.[0]?.sha;
  const verified = current('integration') && sha === version;
  $('#head').textContent = sha?.slice(0, 7) || '미확인';
  if (sha) $('#head').href = repo + sha;
  else $('#head').removeAttribute('href');
  $('#match').textContent = !current('integration') ? '조회 대기' : verified ? '검증본과 일치' : '보고서와 버전 다름';
  $('#match').classList.toggle('pending', !verified);
  renderHistory();
  button.disabled = false;
}
$('#refresh').onclick = update;
update();
setInterval(() => { if (!document.hidden) update(); }, 60000);
document.addEventListener('visibilitychange', () => { if (!document.hidden) update(); });

const chart = $('#chart');
const select = $('#route');
let rows, index, x, step, mark;
function draw() {
  const width = chart.clientWidth, height = chart.clientHeight;
  const pad = 43, end = width - 10;
  step = (end - pad) / (rows.length - 1);
  x = i => pad + step * i;
  const y = ms => 16 + (18 - ms) * (height - 46) / 1.5;
  const path = key => rows.map((row, i) => (i ? 'L' : 'M') + x(i) + ' ' + y(row[key])).join(' ');
  // Only numeric coordinates and constants enter the SVG markup.
  const parts = [
    '<defs><linearGradient id="area" x1="0" y1="0" x2="0" y2="1"><stop stop-color="#4cd3b2" stop-opacity=".38"/><stop offset="1" stop-color="#4cd3b2" stop-opacity=".02"/></linearGradient></defs>'
  ];
  for (const ms of [16.5,17,17.5,18]) {
    parts.push(`<path d="M${pad} ${y(ms)} H${end}" stroke="#e2eaea" stroke-width="1"/>
      <text x="0" y="${y(ms)+4}" stroke="none" fill="#62757a" font-size="11">${ms.toFixed(1)}</text>`);
  }
  const all = rows.length === 63;
  for (let i = 0; i < (all ? 7 : 9); i++) {
    const j = all ? i*9+4 : i;
    parts.push(`<text x="${x(j)}" y="${height-6}" text-anchor="middle" stroke="none" fill="#62757a" font-size="11">${all ? '경로 ' : ''}${i+1}</text>`);
    if (all && i) parts.push(`<path d="M${x(j-4.5)} 16 V${height-30}" stroke="#edf1f1" stroke-width="1"/>`);
  }
  parts.push(`<text x="1" y="10" stroke="none" font-size="10" fill="#62757a">ms</text>
    <path d="${path('max')} V${height-30} H${pad} Z" fill="url(#area)" stroke="none"/>
    <path d="M${pad} ${y(1000/60)} H${end}" stroke="#9b7226" stroke-dasharray="4 4" stroke-width="1.2"/>
    <path d="${path('max')}" stroke="#0a9883" stroke-width="2"/>
    <path d="${path('p99')}" stroke="#5266c2" stroke-width="1.7"/>
    <g><path stroke="#344e54" stroke-dasharray="2 4" stroke-width="1" d="M0 16V${height-30}"/>
    <circle r="5" fill="#08796a" stroke="white"/><circle r="4" fill="#5266c2" stroke="white"/></g>`);
  chart.innerHTML = parts.join('');
  mark = chart.lastElementChild;
  mark.children[1].setAttribute('cy', y(rows[index].max));
  mark.children[2].setAttribute('cy', y(rows[index].p99));
  mark.setAttribute('transform', 'translate(' + x(index) + ' 0)');
  const {route, point, weather, light, max, p99} = rows[index];
  $('#point').replaceChildren(route + ' · ' + point + '번 · ' + weather + ' / ' + light,
    node('small', '최장 ' + max + 'ms  ·  상위 1% 경계 ' + p99 + 'ms'));
}
function jump(i) {
  if (!rows || i === index) return;
  index = (i + rows.length) % rows.length;
  draw();
}
async function setupChart() {
  const data = await readJSON('/timings.json');
  const routes = [...new Set(data.map(row => row.route))];
  routes.forEach((route,i) => select.add(new Option((i+1) + '. ' + route, route)));
  select.onchange = () => {
    rows = select.value ? data.filter(r => r.route === select.value) : data;
    index = rows.reduce((best, r, i) => r.max > rows[best].max ? i : best, 0);
    draw();
  };
  select.onchange();
  new ResizeObserver(draw).observe(chart);
  chart.onpointermove = chart.onpointerdown = e => {
    const position = e.clientX - chart.getBoundingClientRect().left - x(0);
    jump(Math.min(rows.length-1, Math.max(0, Math.round(position / step))));
  };
  $('#prev').onclick = () => jump(index-1);
  $('#next').onclick = () => jump(index+1);
}
setupChart().catch(() => { $('#plot').textContent = '측정 데이터를 불러올 수 없습니다.'; });
