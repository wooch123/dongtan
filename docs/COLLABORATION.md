# 두 PC에서 동탄 산책 Plus 개발하기

`main`은 두 작업을 합치는 기준 브랜치다. 각 PC는 자기 브랜치 하나에서 작업한다. **A는 차량·사람·아파트·주차장, B는 상가·오피스텔의 실제 층별 조사와 재배치**를 맡는다. 아래 기준은 첫 통합 당시의 분담보다 우선한다.

| 담당 | A · [차량·사람·아파트·주차장](PROMPT-MOBILITY.md) | B · [상가·오피스텔 조사와 재배치](PROMPT-PLACES.md) |
|---|---|---|
| 브랜치 | `work/mobility` | `work/places` |
| 소스 | [src/mobility](../src/mobility) | [src/places](../src/places) |
| 주요 파일 | `vehicles.cpp`·`trim.cpp` 차체, `traffic.cpp` 주행, `people.cpp`·`walk.hpp` 보행자, `residences.cpp` 아파트·주거동, `parking.cpp`·`bays.cpp` 주차장, 도로·보도와 진입부 | `preview.cpp` 배치, `houses.cpp` 상가·오피스텔·복합건물 저층부, `storefront.cpp` 점포, `architecture.cpp` 창호·외벽, `signs.cpp` 간판, 일반 가로 시설과 식생 |
| 기존 자료 | `assets/streets.map`, `district.bin`, `body*.bin`, `wheel*.bin`, 표면 번호 00·01·10·12~22 | `assets/rooms/`, `crown*.bin`, 가로수 잎, 표면 번호 02~09·11·23 |
| 추가 파일 | `assets/mobility/`, `qa/mobility/`, `docs/mobility/` | `assets/places/`, `qa/places/`, `docs/places/` |

## 이번 작업의 경계

| 대상 | A · 이 PC | B · 상대 PC |
|---|---|---|
| 일반 아파트 | 기존 동의 위치·방향·간격·층 반복, 공동현관, 단지 출입구부터 도로까지 | 상가 조사 중 확인한 동 정보나 진입 위치를 출처와 함께 전달 |
| 상가와 오피스텔 | 건물 밖 보도·경사로와 주차 동선 | [건물 단위 조사](places/SURVEY.md), 재배치, 오피스텔 상층을 포함한 건물 전체, 점포별 층·간판·출입문 |
| 주상복합 | 주거 타워와 공동현관 접근로 | 저층부 외곽·상가 층수·점포·상가 출입구. 주거동이 올라갈 지붕 높이 전달 |
| 미구현 주차장 | 진출입·회전 공간·노면·구획·차량·전용 차단기와 정산기 | 건물 측 차고 개구부와 벽 부착 간판, 도로와 만나는 위치 전달 |
| 도로변 | 보행자와 차량 디자인, 배치와 움직임, 단지 경계 안의 전용 설비 | 일반 가로수·벤치·볼라드·정류장 등 공용 시설. 새 입구를 막으면 B 쪽에서 이동 |

- [건물 분류](../src/buildings.hpp)는 프로젝트의 작업 기준이다. 현재 `Mixed`는 ID 1·4·15·43·44·58이고 8·9·22·33은 B가 맡는다. 그 외 용도 코드 2001은 A의 `Apartment`, 나머지는 B의 `Places`로 보낸다. 코드와 ID는 실제 용도에 대한 증거가 아니다. 층수만 보고 아파트로 바꾸지 않는다. 조사 결과와 다르면 근거를 남기고 통합 변경으로 분류를 바로잡는다.
- `World::build`에서 `places::prepareBuildings`가 먼저 배치를 정한다. B는 자기 건물만 변경하고 A의 단독 아파트 ID와 윤곽은 보존한다. 배치 변경은 그리기와 충돌, 스폰, 미니맵이 함께 사용하는 `World::data`에 반영한다. 로컬 원본을 덮어쓰지 않는다. A의 단독 아파트는 `World::apartment`에서 그린다.
- 주상복합은 B의 `World::house`에서 저층부를 한 번만 만든다. `buildings::Podium{centre, floors, top}`을 A의 `World::apartmentTowers`에 전달한다. `top`은 월드 좌표의 지붕 높이다. 저층부 위치나 층수가 바뀌면 양쪽은 지붕 위 동의 위치와 높이, 입구·차로 간섭을 함께 재검사한다. 기존 `World::facadeDetail`과 `places::roofPlant`는 A도 호출한다. B는 상가 전용 변경을 해당 용도로 제한한다.
- 새 단지·주차장 전용 설비는 A 폴더에 둔다. 기존 반석산 차단기와 공용 목책은 B의 `entranceObjects`에 유지해 중복 배치하지 않는다. 주차장 부지가 불명확하면 후보로 기록하고 현황과 설계안을 구분한다. 2번 기존 주차장, 9번 입구 주차 구간과 다른 빈 부지를 각각 확인한다.
- 조정 요청은 각자 문서 폴더에 **지도 모드, 지점·건물 ID, 도로 쪽 면과 상대 위치, 폭·방향·회전 여유, 근거, 상대에게 필요한 변경**을 기록한다. 공개 도로의 좌표는 공유할 수 있다. 로컬 건물 원본에서 뽑은 좌표·도형·캡처는 로컬에만 둔다.

## 맞물리는 부분

- [A·B 통합 검증 기록](INTEGRATION.md)에서 1·2번 횡단보도, 4번 버스와 보행 경로의 현재 기준을 확인한다. `src/mobility/streets.hpp`의 `crossings`와 `busBay`, `src/mobility/walk.hpp`의 `walks`를 양쪽에서 참조한다. A가 좌표를 바꾸거나 B가 인접 시설물을 옮기면 양쪽 전용 검사도 함께 실행한다.
- 횡단보도와 정지선, 차량의 정지·회전은 A가 맞춘다. 신호등 지주, 기구와 정류장 쉘터는 B가 만든다. 버스의 차체·행선 표시 위치는 A가 맡고 표시용 이미지와 글자 슬롯은 B가 관리한다. 기존 간판 ID는 재배열하지 않는다.
- A는 골목 입구, 통행 폭과 차량 회전 영역을 확보한다. B는 상가 출입구, 적치물과 벤치를 배치할 때 이 공간을 비운다.
- 단위는 m, +x는 동쪽, +z는 북쪽이다. 높이는 `ground(p)`를 기준으로 잡는다. 지오메트리 생성 전에 `select(p, detail)`로 타일과 상세도를 정한다. 충돌이 필요한 물체는 `block` 또는 `solid`를 함께 둔다. 작은 장식은 근거리 상세도에 두고, 새 무작위 배치는 위치·ID 기반의 별도 시드로 고정한다.
- [World::build](../src/world.cpp)는 두 영역을 순서대로 호출한다. 공통 `src/buildings.*`, `src/*.hpp`, 루트의 엔진 소스, 셰이더, 빌드·검증 스크립트, 지도 형식과 재질 ID는 통합 영역이다. 새 함수는 우선 담당 폴더의 헤더와 자유 함수로 만들고 기존 생성 함수에서 호출한다. 두 소스 폴더 바로 아래의 새 `.cpp`는 자동 빌드되며 서로 같은 파일명도 허용한다. 새 에셋과 별도 QA 파일은 자동으로 로드되지 않는다.
- 공통 변경이 필요하면 요청하는 함수 시그니처·좌표·ID와 테스트를 명시해 별도 통합 변경으로 먼저 합의한다. 두 PC에서 같은 공통 파일을 독립적으로 수정하지 않는다.

## 시작과 검증

두 PC 모두 기존 복제본에서 작업 상태를 확인하고 `git fetch origin` 후 해당 브랜치로 전환한다. 처음 등록된 원격 브랜치가 있다면 `git switch --track origin/work/places`와 같이 가져온다. 이미 로컬 브랜치가 있으면 `git switch work/places` 후 `git pull --ff-only`를 사용한다. A는 위 예시의 `places`를 `mobility`로 바꾼다. 분기된 이력이나 기존 변경을 강제 초기화하지 않는다.

1. 자기 브랜치를 최신 원격 작업과 맞춘 뒤 `git merge origin/main`으로 통합된 변경을 받는다. 같은 기준 커밋과 지도 모드에서 비교한다.
2. Windows x64와 Visual Studio C++ 데스크톱 도구에서 아래 명령을 순서대로 실행한다. 각 단계의 종료 코드를 확인한다. 출력 파일은 로컬에만 둔다.

```powershell
.\build.cmd
$run = Start-Process -FilePath .\DongtanPlus.exe -ArgumentList '--test','--compact-textures' -WindowStyle Hidden -Wait -PassThru
$run.ExitCode
Get-Content test-results.txt
.\qa\verify.cmd --compact-textures
.\qa\mobility\check.cmd --reuse
.\qa\places\check.cmd
.\qa\motion.cmd --compact-textures
.\build\motion.exe --compact-textures --closeups
.\qa\check-scope.ps1
git diff --check
git diff --cached --check
```

3. `--test`에서 지도 모드, 9개 지점과 충돌 검사를 확인한다. `qa\verify.cmd`는 81개 조건, 경로 연결과 교통·UI를 확인한다. `qa\motion.cmd`는 1080p에서 5,400프레임의 p99·최장 간격·25ms 초과 횟수를 출력한다. [성능 안내](../PERFORMANCE.md)도 참고한다.
4. [범위 검사](../qa/check-scope.ps1)는 브랜치 커밋, 스테이징, 미스테이징, 추적되지 않은 파일을 확인한다. `origin/main`을 아직 가져오지 않은 경우 `-Base main`을 쓸 수 있다. 경계 밖 변경이 나타나면 사용자 작업은 보존하고 대상 변경을 분리한다.
5. 담당 경로만 커밋하고 해당 브랜치에 푸시한다. PR에는 지도 모드, 확인 지점과 카메라, 테스트 결과, 남은 겹침·성능 문제를 쓴다. 통합 담당은 한 PR씩 `main`에 병합한다. 다음 브랜치는 새 `origin/main`을 반영한 후 다시 검증한다. 두 브랜치를 계속 쓸 때는 이력을 유지하는 병합을 권장한다.

새 복제본은 도로와 가상 건물 배치를 사용한다. 사용 가능한 로컬 원본을 `assets/dongtan.map`에 두면 건물만 그 파일에서 읽는다. `test-results.txt`의 `buildings preview` 또는 `buildings local`로 확인한다. 공개 배치로 진행한 결과에 원본 지도를 검증했다고 쓰지 않는다.
