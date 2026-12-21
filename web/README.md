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
node --test web/*.test.mjs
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

## 진행률과 사진

작업 카드는 GitHub 기록과 독립적으로 3초마다 확인한다. 담당 PC에서 작업을 시작할 때 검증까지 포함한 단계들을 정하고, 각 단계를 실제로 완료하는 시점에 실행한다. 작업명과 단계명은 공개 정보만 사용한다. 대화와 터미널 내용은 수집하지 않는다.

```powershell
node web/report.mjs a start "차고 앞 보도" "거리뷰 대조" "보행면 구현" "이동 검사" "비교판 확인"
node web/report.mjs a step 1
node web/report.mjs a pause
node web/report.mjs a step 2
node web/report.mjs a touch
node web/report.mjs a step 3
node web/report.mjs a finish 20261221-80-32
```


같은 단계에서 다음 구역의 독립 작업을 시작할 때는 `node web/report.mjs a focus "다음 골목 보도 조사"`로 표시한다. 진행률과 원래 작업명은 유지된다. 문구를 바꾸면 직전 문구를 대체한다. 인수 없이 `focus`를 실행하거나 다음 단계로 넘어가면 병행 문구가 사라진다. 단계 이름에 구분자 ` · 병행 `을 넣지 않는다. 진행 중에만 쓸 수 있으며 기존 단계를 되풀이하는 대신 현재 작업을 알리는 용도다.

`step N`은 완료한 단계 수다. 같은 수로 보류를 해제할 수 있다. 15분이 지나도 같은 단계를 수행 중이면 실제로 확인한 뒤 `touch`로 보고한다. `finish`가 끝 단계다. 사진이 없는 인프라 변경은 사진 ID를 생략한다. B는 운영 중인 릴리스 디렉터리에서 `a` 대신 `b`를 사용한다. B의 상태는 서버가 직접 읽고 A는 서명된 이벤트를 보낸다. 운영 폴더는 릴리스 상위의 `data`이며 별도 테스트 시 `DONGTAN_STATE`로 지정할 수 있다. `publisher.txt`는 A의 상태 발행용 공개키(SPKI DER, base64url)다.

### 비교판 발행

- B가 기존 수신자 전용 절차대로 `docs/places/comparisons/YYYYMMDD/이름.png.cms`를 `work/places`에 올리고 해당 지역 문서에 비교판 링크와 거리뷰 출처를 적는다. A와 B가 같은 현장을 작업했다면 완료 시 동일한 `YYYYMMDD-이름`을 지정한다.
- A의 수집기 `node web/sync.mjs --watch`는 60초 간격으로 별도 Git 참조를 갱신한다. `--check --local`은 로컬 원격 추적 브랜치 검사만 수행한다. 미발행 자료는 A가 다시 실행되면 따라잡는다. 복호화한 PNG는 메모리에서 별도의 앨범 키로 암호화한 후 전송한다. 웹 호스트에는 암호문과 공개 목록만 저장한다.
- A의 사용자별 앱 데이터 안에만 `DongtanMonitor/publisher.json`과 `collector.json`을 둔다. 전자는 Ed25519 서명용 개인키와 앨범 키이고 후자는 OpenSSL과 기존 수신자 자료 위치다. 재배포 시 기존 키를 유지한다. 서버, Git, 로그, 채팅으로 키를 복사하지 않는다.
- 본인 기기에서 **이 기기 연결**을 눌러 표시된 코드만 확인한다. 소유자가 확인한 기기에 한해 A에서 `node web/report.mjs approve <16자리코드>`를 실행한다. 요청 유효 시간은 10분이다. 열람 키는 해당 브라우저의 공개키로 감싸서 전달하고 개인키는 브라우저에만 남는다. **이 기기 연결 해제**는 해당 브라우저의 키를 삭제한다.

## 작업 시간과 반복 기록

- A가 단계 변경과 승인 대기를 로컬에 기록한다. `effort.mjs`의 `account(events, pauses, from, until)`은 시작·종료 시각(밀리초) 사이의 PC별 구간을 집계한다. events는 공개 단계 보고에 role(a/b)을 붙인 항목이다. 작업 유형을 더 정확히 알면 kind를 지정한다. pauses는 role, start, end이며 겹치는 대기는 한 번만 센다.
- 동일 입력으로 다시 수행할 근거가 없는 작업만 repeat로 표시한다. 수정 후 재검사는 change, 실패 후 재시도는 retry, 필수 통합 검사는 control로 기록한다. 이 분류가 없는 작업은 first다. 재사용한 근거는 role, kind, name, at으로 중복 없이 별도 기록한다. 미기록 시간을 절약량으로 환산하지 않는다.
- `safeReport`를 통과한 집계와 짧은 재사용 근거만 기존 A 서명으로 `/live/effort`에 전송한다. 경로·명령·화면·원본 자료는 전송하지 않는다. 분모는 각 PC의 보고된 누적 시간이다. 실제 경과는 시작부터 집계 시점까지다. 공백을 근무 시간으로 추정하지 않고 종료 이후는 제외한다.


### 검사 반복 점검

`node web/check-runs.mjs <검사기록.ndjson>`으로 기존 기록을 읽는다. 명령을 실행하거나 웹에 원본을 전송하지 않는다. 각 줄에는 입력 식별자 `key`, 빌드 식별자 `product`, 검사와 인수 `cmd`, 결과 `success`, 시간 `ms`, 로그의 `path`와 `hash`가 들어간다. 다른 검사의 결과를 재사용한 줄에는 `ms`를 0으로 두고 `sourceKey`에 앞서 통과한 입력 식별자를 넣는다.

- `repeatCandidates`는 같은 입력·빌드·명령이 이미 통과했는데 다시 실행한 건수다. 의도적인 재현과 장시간 검사는 담당자가 사유를 확인한다. 실패 뒤 복구 검사는 이 수치에서 빠진다.
- `reused`는 빌드·명령·기록 경로·해시가 일치하는 앞선 성공 기록까지 따라갈 수 있는 참조다. `referenceMs`는 원래 검사들의 실행시간 합이다. 병렬 실행이 있어 실제 단축 시간은 별도 측정해야 한다.
- 이미 통과한 대상에 재사용 기록이 다시 들어오거나 참조가 처음의 성공 기록으로 되돌아가면 중복분을 제외한다. 참조에 실행 시간이 기입된 경우도 미확인으로 분리한다. 이때 앞서 확인한 기록은 다음 중복 검사에 쓴다.
- 증거 누락과 끊긴 참조는 `unverified`로 집계하고 종료 코드 2를 반환한다. 이 도구는 기록 간 일치 여부만 검사한다. 검사를 실제로 생략하려면 실행기에서 입력과 실행 파일 및 로그의 현재 해시도 확인한다.
