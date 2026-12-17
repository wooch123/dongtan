# 두 PC에서 동탄 산책 Plus 개발하기

`main`은 두 작업을 합치는 기준 브랜치다. 각 PC는 자기 브랜치 하나에서 작업한다. 같은 장소를 꾸며도 **바닥·이동은 A, 고정된 입체물은 B**가 담당한다. 주차된 차량과 자전거는 A에 속한다.

| 담당 | A · [거리와 이동수단](PROMPT-MOBILITY.md) | B · [건물과 거리 오브젝트](PROMPT-PLACES.md) |
|---|---|---|
| 브랜치 | `work/mobility` | `work/places` |
| 소스 | [src/mobility](../src/mobility) | [src/places](../src/places) |
| 주요 파일 | `streets.cpp` 차선·연석·중앙분리대 바닥, `sidewalk.cpp` 보행로·점자·배수구·노면 문자, `vehicles.cpp` 차체, `parking.cpp` 주차·버스, `traffic.cpp` 주행, `people.cpp` 보행자 | `houses.cpp` 건물·점포, `architecture.cpp` 외벽, `signs.cpp` 간판 글자와 표지판 도안, `utilities.cpp` 신호등·가로등·볼라드·펜스, `furniture.cpp` 정류장·벤치·차단기, `cameras.cpp` CCTV, `nature.cpp` 식생, `plaza.cpp` 광장, `preview.cpp` 대체 배치 |
| 기존 자료 | `assets/streets.map`, `district.bin`, `body*.bin`, `wheel*.bin`, 표면 번호 00·01·10·12~22 | `assets/rooms/`, `crown*.bin`, 가로수 잎, 표면 번호 02~09·11·23 |
| 추가 파일 | `assets/mobility/`, `qa/mobility/`, `docs/mobility/` | `assets/places/`, `qa/places/`, `docs/places/` |

## 맞물리는 부분

- [A·B 통합 검증 기록](INTEGRATION.md)에서 1·2번 횡단보도, 4번 버스와 보행 경로의 현재 기준을 확인한다. `src/mobility/streets.hpp`의 `crossings`와 `busBay`, `src/mobility/walk.hpp`의 `walks`를 양쪽에서 참조한다. A가 좌표를 바꾸거나 B가 인접 시설물을 옮기면 양쪽 전용 검사도 함께 실행한다.
- 횡단보도와 정지선, 차량의 정지·회전은 A가 맞춘다. 신호등 지주, 기구와 정류장 쉘터는 B가 만든다. 버스의 차체·행선 표시 위치는 A가 맡고 표시용 이미지와 글자 슬롯은 B가 관리한다. 기존 간판 ID는 재배열하지 않는다.
- A는 골목 입구, 통행 폭과 차량 회전 영역을 확보한다. B는 건물 출입구, 적치물과 벤치를 배치할 때 이 공간을 비운다. 같은 좌표에 영향을 주면 지점 번호, `(x,z)`, 필요한 폭, 충돌 반경을 각자 문서 폴더에 기록해 상대에게 공유한다.
- 단위는 m, +x는 동쪽, +z는 북쪽이다. 높이는 `ground(p)`를 기준으로 잡는다. 지오메트리 생성 전에 `select(p, detail)`로 타일과 상세도를 정한다. 충돌이 필요한 물체는 `block` 또는 `solid`를 함께 둔다. 작은 장식은 근거리 상세도에 두고, 새 무작위 배치는 위치·ID 기반의 별도 시드로 고정한다.
- [World::build](../src/world.cpp)는 두 영역을 순서대로 호출한다. 공통 `src/*.hpp`, 루트의 엔진 소스, 셰이더, 빌드·검증 스크립트, 지도 형식과 재질 ID는 통합 영역이다. 새 함수는 우선 담당 폴더의 헤더와 자유 함수로 만들고 기존 생성 함수에서 호출한다. 두 소스 폴더 바로 아래의 새 `.cpp`는 자동 빌드되며 서로 같은 파일명도 허용한다. 새 에셋과 별도 QA 파일은 자동으로 로드되지 않는다.
- 공통 변경이 필요하면 요청하는 함수 시그니처·좌표·ID와 테스트를 명시해 별도 통합 변경으로 먼저 합의한다. 두 PC에서 같은 공통 파일을 독립적으로 수정하지 않는다.

## 시작과 검증

새 환경은 담당 프롬프트의 복제 명령을 사용한다. 기존 복제본은 작업 상태를 확인하고 `git fetch origin` 후 해당 브랜치로 전환한다. 처음 등록된 원격 브랜치가 있다면 `git switch --track origin/work/places`와 같이 가져온다. 이미 로컬 브랜치가 있으면 `git switch work/places` 후 `git pull --ff-only`를 사용한다. A는 위 예시의 `places`를 `mobility`로 바꾼다. 분기된 이력이나 기존 변경을 강제 초기화하지 않는다.

1. 자기 브랜치를 최신 원격 작업과 맞춘 뒤 `git merge origin/main`으로 통합된 변경을 받는다. 같은 기준 커밋과 지도 모드에서 비교한다.
2. Windows x64와 Visual Studio C++ 데스크톱 도구에서 아래 명령을 순서대로 실행한다. 각 단계의 종료 코드를 확인한다. 출력 파일은 로컬에만 둔다.

```powershell
.\build.cmd
$run = Start-Process -FilePath .\DongtanPlus.exe -ArgumentList '--test','--compact-textures' -Wait -PassThru
$run.ExitCode
Get-Content test-results.txt
.\qa\verify.cmd --compact-textures
.\qa\motion.cmd --compact-textures
.\qa\check-scope.ps1
git diff --check
git diff --cached --check
```

3. `--test`에서 지도 모드, 9개 지점과 충돌 검사를 확인한다. `qa\verify.cmd`는 81개 조건, 경로 연결과 교통·UI를 확인한다. `qa\motion.cmd`는 1080p에서 5,400프레임의 p99·최장 간격·25ms 초과 횟수를 출력한다. [성능 안내](../PERFORMANCE.md)도 참고한다.
4. [범위 검사](../qa/check-scope.ps1)는 브랜치 커밋, 스테이징, 미스테이징, 추적되지 않은 파일을 확인한다. `origin/main`을 아직 가져오지 않은 경우 `-Base main`을 쓸 수 있다. 경계 밖 변경이 나타나면 사용자 작업은 보존하고 대상 변경을 분리한다.
5. 담당 경로만 커밋하고 해당 브랜치에 푸시한다. PR에는 지도 모드, 확인 지점과 카메라, 테스트 결과, 남은 겹침·성능 문제를 쓴다. 통합 담당은 한 PR씩 `main`에 병합한다. 다음 브랜치는 새 `origin/main`을 반영한 후 다시 검증한다. 두 브랜치를 계속 쓸 때는 이력을 유지하는 병합을 권장한다.

새 복제본은 도로와 가상 건물 배치를 사용한다. 사용 가능한 로컬 원본을 `assets/dongtan.map`에 두면 건물만 그 파일에서 읽는다. `test-results.txt`의 `buildings preview` 또는 `buildings local`로 확인한다. 공개 배치로 진행한 결과에 원본 지도를 검증했다고 쓰지 않는다.
