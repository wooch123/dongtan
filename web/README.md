# 동탄 산책 Plus 웹 모니터

[개발 현황](https://dongtan.dove9999.com/)은 `codex/monitor` 브랜치에서 관리한다. 웹 서버와 게임 실행은 독립적이다.

## 화면 읽기

- 변경 기록은 GitHub의 공개 브랜치 `work/mobility`, `work/places`, `codex/integration-materials`별 최신 커밋 3개다. 각 항목을 누르면 해당 커밋으로 이동한다.
- 호스트가 5분마다 GitHub를 조회한다. 열린 화면은 1분마다, 탭으로 돌아올 때, 새로고침 버튼을 누를 때 호스트의 결과를 읽는다. 서버가 재시작하면 첫 조회까지 기다린다. 일시적으로 실패한 브랜치는 이 프로세스에서 마지막으로 확인한 기록과 시각을 남긴다.
- 검증본 표시는 보고서가 포함된 통합 커밋의 전체 SHA와 대조한다. 이후 다른 커밋을 발견하면 검증 대기로 표시한다. 문서만 바뀐 경우에도 재확인이 필요하다.
- 성능과 충돌 수치는 [원본 지도 검증 보고서](../docs/mobility/INTEGRATION-1221.md)의 표본이다. 차트에서 경로를 선택한 뒤 포인터나 화살표 버튼으로 지점을 이동한다. 실제 디스플레이의 현재 프레임 간격은 수집하지 않는다.

## 실행과 갱신

Node.js 24에서 의존성 설치 없이 실행한다.

```powershell
node --test web/monitor.test.mjs
node web/server.mjs
```

- 서버는 루프백의 18731번 포트에서만 수신한다. 기존 Cloudflare Tunnel이 해당 호스트명으로 들어온 요청을 전달한다. SSH 연결이나 게임 프로세스가 필요하지 않다.
- 별도 체크아웃 없이 검토한 커밋의 `web/`만 `git archive`로 버전별 새 디렉터리에 추출한다. 서버는 시작 시 파일을 읽으므로 새 버전 테스트 후 작업의 실행 경로를 전환하고 재시작한다. 실패하면 이전 버전의 실행 경로로 복구한다.
- 공개할 데이터는 직접 검토한다. 원본 지도와 좌표, 사진, 로컬 경로, 전체 로그, 인증정보를 포함하지 않는다. 저장소 전체나 상위 디렉터리를 문서 루트로 제공하지 않는다.
- 새 검증 보고서를 게시할 때 `public/index.html`의 요약·링크·검증 버전, `public/app.js`의 전체 커밋 ID와 차트 범위, `public/timings.json`의 경로별 요약, `monitor.test.mjs`의 기대값을 함께 갱신한다. GitHub 변경 기록은 따로 배포할 필요가 없다.

## 운영 확인

호스팅 PC에서 `DongtanMonitor` 예약 작업이 부팅 시 LOCAL SERVICE로 시작한다. 작업이 실패하면 1분 뒤 재시도한다. 실행 중인지와 각 브랜치의 상태를 다음 명령으로 확인한다.

```powershell
Get-ScheduledTask -TaskName DongtanMonitor | Select-Object TaskName,State
Get-NetTCPConnection -LocalPort 18731 -State Listen | Select-Object LocalAddress,LocalPort
Invoke-RestMethod http://127.0.0.1:18731/status.json
Invoke-RestMethod https://dongtan.dove9999.com/status.json
```

세 브랜치의 `ok` 및 마지막 성공 시각 `checked`를 함께 확인한다. 원격 호출만 실패하면 DNS와 터널의 해당 호스트 경로를 확인한다. 루프백과 원격에서 모두 실패하면 작업 상태와 릴리스 경로를 먼저 확인한다.
