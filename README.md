# 동탄 산책 Plus · 메타폴리스로

## GitHub에서 시작하기

Windows x64에서 Visual Studio의 C++ 데스크톱 개발 도구와 Windows SDK를 설치한 뒤 다음 명령을 순서대로 실행합니다. 필요한 모델·재질·셰이더 소스는 저장소에 포함됩니다.

```powershell
git clone https://github.com/wooch123/dongtan.git
Set-Location dongtan
.\build.cmd
.\compact.cmd
```

- `DongtanPlus.exe`는 시작할 때 선택한 GPU의 전용 메모리 사용량을 확인해 텍스처 크기를 정합니다. `compact.cmd`로 경량 텍스처를 지정하거나 전용 메모리가 4GiB 이상이면 `DongtanPlus.exe --full-textures`로 원래 해상도를 지정할 수 있습니다. [선택 기준과 비교 측정 방법](PERFORMANCE.md)을 참고하세요.
- 공개판은 도로·보행로와 **개발용 대체 건물 배치**를 사용합니다. 원본 건물 데이터의 이용 범위에 따라 `assets/dongtan.map`은 Git에서 제외했습니다. 사용 가능한 국내 로컬 원본이 있으면 이 경로에 둘 때 건물만 자동으로 읽습니다. 도로·보행로·정류장은 양쪽 모두 `assets/streets.map`을 사용합니다. 아래 재현 범위와 기준 측정값은 원본 지도 기준입니다.
- 두 PC의 [작업 영역과 통합 순서](docs/COLLABORATION.md)를 확인하세요. 전달용 프롬프트는 [A · 차량·사람·아파트·주차장](docs/PROMPT-MOBILITY.md)과 [B · 상가·오피스텔 조사와 재배치](docs/PROMPT-PLACES.md)에 있습니다.

[지정한 구글 지도 위치](https://maps.app.goo.gl/ii9fsaR3S7o6Bo2F8)의 전체 플러스 코드는 **8Q99632F+P4X**입니다. 중심 좌표는 북위 37.2018625°, 동경 127.072859375°입니다. 중심에서 반경 500m까지 걸을 수 있습니다. 경계 밖에도 원경용 건물과 지형이 이어집니다.

## 실행과 조작

Windows 10/11 x64와 Direct3D 11 지원 GPU가 필요합니다. 압축을 풀고 **DongtanPlus.exe**를 실행하세요. 실행 파일 옆에 **assets** 폴더를 두세요. 초기 로딩 때 도시와 그림자를 생성합니다. 일시정지 화면이 보이면 클릭하거나 Enter를 누르세요.

| 입력 | 동작 |
|---|---|
| W A S D, 마우스 | 이동, 시점 회전 |
| Shift를 누르고 이동 | 달리기 |
| 방향키 | 시점 회전 |
| G | 맑음 → 비 → 눈 |
| T | 낮 → 해 질 녘 → 초저녁 |
| M, 숫자 1~9, R | 지도, 지점 이동, 처음 위치로 복귀 |
| H | 전체 안내 → 미니맵만 표시 → 모두 숨김 |
| L | 주행 차량 및 보행자 표시와 동작 전환 |
| N | 음소거 전환 |
| F7 | 경량 모드 전환 |
| F8 | 출력이 약 210만 화소 이하일 때 가로·세로 2배로 렌더링하는 고화질 모드 전환 |
| F9 | 느려진 시점과 위치를 성능 로그에 표시 |
| F10 | 일시정지 후 현재 성능 로그 폴더 열기 |
| F11 | 전체 화면 전환 |
| F12, Shift + F12 | 화면 안내 없이 저장, 미니맵을 포함해 저장 |
| Esc, Enter | 일시정지, 재개 |
| 일시정지 중 Q | 종료 |

화면 좌하단의 **미니맵**은 북쪽이 위입니다. 화살표는 현재 위치와 바라보는 방향을 나타냅니다. 건물, 도로, 횡단보도, 중앙분리대, 정류장을 표시하고 가장자리와 모서리에서 점차 투명해집니다. 반경 500m에 가까워지면 이동할 수 있는 범위가 표시됩니다. M을 누르면 전체 지도가 열리고 이동이 일시 정지됩니다. M 또는 Esc로 닫습니다. 사진은 실행 파일 옆 `captures` 폴더에 PNG로 저장됩니다.

**단지 정문**을 마주 보는 보도에서 시작하려면 `DongtanPlus.exe --gate-front`를 실행합니다. 차단기 옆에서 차량의 진입과 출차를 보려면 `DongtanPlus.exe --estate-gate`를 사용합니다. G로 날씨, T로 시간대를 바꿀 수 있습니다. [네이버 거리뷰 대조 기록](docs/NAVER-STREETVIEW.md)에 현장에서 보이는 구조와 게임에서 조정한 부분을 구분했습니다. [11차 통합 검사](docs/INTEGRATION-RECOVERY.md)에는 검사 창의 항상 위 설정 해제, 원본 지도 첫 실행과 화면 표시 간격, 워터밸리 상가와 두 지도의 충돌 검사 결과를 기록했습니다. [10차 기록](docs/INTEGRATION-CLOCK.md)도 확인할 수 있습니다.

[8차 통합 검사](docs/INTEGRATION-FIRST-REFRESH.md)에서 첫 120장의 표시 간격, 노작로 상가와 보도 충돌 검사를 확인할 수 있습니다.

[7차 통합 검사](docs/INTEGRATION-COMPOSITOR.md)에서는 Windows 화면 갱신과 스레드 복귀 지연, 동일하이빌의 공용문과 상가, 두 지도의 충돌 검사 결과를 비교했습니다. [6차 통합 검사](docs/INTEGRATION-DISPLAY.md)에서 119.88Hz 화면 동기화, 첫 실행과 실제 출력의 차이, 남광장 상가 및 충돌 검사 결과를 볼 수 있습니다. [5차 통합 검사](docs/INTEGRATION-MEMORY.md)에서 첫 입력 전 GPU 버퍼 교체, 정문 10분 주행과 반복 실행, 워터밸리 상가 및 충돌 검사 결과를 확인할 수 있습니다. [4차 측정](docs/INTEGRATION-PACING.md)에는 단지 경로에서 발생했던 간헐적인 급락을 기록했습니다.

**운전자 매장 방문**은 `DongtanPlus.exe --market-visit`으로 시작합니다. 운전자가 차에서 내려 미래마켓24 유리문 옆에 들렀다가 같은 차량으로 돌아옵니다. `DongtanPlus.exe --two-bays`를 실행하면 나란한 두 주차면에서 차가 한 대씩 교대하는 모습을 볼 수 있습니다. [3차 통합 검사와 실행 조건](docs/INTEGRATION-VISIT.md)에 두 지도에서 확인한 결과와 남은 프레임 지연을 정리했습니다.

**추천 경로**는 1번에서 시작해 북쪽 상가를 본 뒤, 2번에서 남쪽으로 돌아 파라곤과 슈퍼 앞 주차장을 살피는 코스입니다. 3번에서 서쪽 메타폴리스 타워를 보며 G를 누르면 노면 반사를 확인할 수 있습니다. 초저녁 비는 T 두 번과 G 한 번으로 볼 수 있습니다. 시간대와 날씨는 지점을 옮겨도 유지됩니다.

## 다른 PC에서 느려질 때

일반 실행 중 성능을 자동으로 기록합니다. 끊기는 순간에 **F9**를 누른 뒤 **F10**으로 로그 폴더를 엽니다. 종료 후 해당 실행의 `.log` 파일을 확인하세요. 기본 경로는 실행 파일 옆 `logs`, 대체 경로는 `%LOCALAPPDATA%\DongtanPlus\logs`입니다. 로그는 로컬에만 저장됩니다. 프로젝트 폴더에서 `python -B qa/frame_report.py`를 실행하면 최근 로그의 25ms 초과 횟수와 지연이 컸던 프레임을 확인할 수 있습니다.

**diagnose.cmd**를 실행하면 날씨·경량 모드·해상도에 따른 차이를 8개 조건에서 측정합니다. 6~8번은 같은 교차로 화면에서 설정만 바꿉니다. 결과 파일 끝의 `RESULT CASE`에서 조건별 차이를 비교할 수 있습니다. 필드별 해석과 측정 방식은 [성능 진단 안내](PERFORMANCE.md)에 정리했습니다.

## 배치와 재현 범위

2023년 7월 촬영된 Google 지도 스트리트뷰의 사용자 제공 파노라마(미루아빠)를 지도에서 열어 확인했습니다. 교차로의 네 방향, 동쪽 에코스쿨삼거리와 노작로, 서쪽 동탄반석로 교차로 주변을 살펴봤습니다. 장면은 C++로 생성했으며 파노라마 파일은 포함하지 않았습니다.

| 지점 | 배치에 반영한 내용 |
|---|---|
| 1 메타폴리스로 | 모서리가 깎인 스타프라자와 GS25, 맞은편 폰할인마트·아이디헤어·본도시락, 판촉 아치, 신호등, 분할 횡단보도 |
| 2 파라곤 앞 | 적갈색 상가와 스타벅스, 남서쪽 마트 앞 주차장, 화물차, 벤치와 볼라드 |
| 3 스타프라자 | 노작로 방향 검은 중앙 펜스, 마름모 노면 표시, 백색·회색 주차 차량과 이륜차 |
| 4 에코스쿨삼거리 | 노작로의 넓은 차도, 표지판, 주황색 버스, 공원 주차장 진입부 |
| 5 동탄반석로 | 대로와 상가 모퉁이, 공동주택, 교차로의 차선과 신호 |
| 6 신라스테이 | 호텔과 근처 상가, 양쪽 보도와 중앙 펜스 |
| 7 남광장 | 지도에 표시된 보행 공간, 화단, 벤치와 점포 |
| 8 메타폴리스 | 지도상 고층 건물의 윤곽과 층수, 옥상의 원형 구조 |
| 9 반석산 입구 | 숲과 진입 차단기, 울타리, 주차 구역 |

건물 외곽선·도로 중심선과 지형은 아래 공간 자료에서 변환했습니다. 장면 전체에 건물 도형 314개, 도로 구간 269개, 보행·자전거 경로 228개, 정류장 27개가 있습니다. 이 수치는 원경도 포함합니다. 근거리 지형은 2m 간격으로 보간하고 시가지의 옥상 높이 영향을 줄였습니다.

파노라마 연결이 없는 구간, 건물 뒷면, 점포 안쪽, 세부 차선 폭, 일부 간판·층수와 가로수 위치는 추정했습니다. 촬영 시점과 지도 자료의 시점이 다릅니다. 판독이 어려운 상호에는 가상 이름을 사용했습니다. 대부분의 주차 차량은 고정되어 있습니다. 2번 주차장과 단지 입구를 드나드는 차량, 신호, 가상 보행자, 옷과 우산 등은 별도로 제작한 시뮬레이션입니다. 교통량과 신호 주기, 버스의 표시 번호와 행선지, 광고, 진열 상품과 남광장 좌석은 연출한 요소입니다. 실시간 교통이나 현재 영업 상황을 보여 주지 않습니다. 건물 내부에는 들어갈 수 없습니다. 작은 시설물의 위치나 충돌 경계가 일부 어긋날 수 있습니다.

## 거리와 보행

- 차량 71대가 여섯 경로에서 움직입니다. 앞차, 보행 중인 플레이어와의 거리 및 신호에 따라 감속하고, 네 차종의 바퀴는 실제 이동 거리에 맞춰 회전합니다. 주행·제동 등화, 차체 그림자, 젖은 도로의 빛과 접근 방향별 엔진음이 함께 바뀝니다.
- 보행자 24명이 보도와 광장을 따라 걷거나 횡단보도에서 기다립니다. 다리와 팔을 관절에 따라 움직이고 날씨에 따라 우산과 외투를 사용합니다. 행인은 장면 연출용이며 실제 사람과의 충돌이나 복잡한 군중 행동까지 계산하지 않습니다.
- 교차로의 점형·선형 점자블록, 배수구와 가로수, 상가의 입체 창틀과 돌출 간판, 점포 유리 너머로 시점에 따라 달라지는 실내를 추가했습니다. 지붕과 나무 등은 위에서 내려다본 깊이 지도를 이용해 빗방울과 눈송이를 가립니다.
- 신호는 40초 주기를 쓰며 주변의 모든 실제 교통 규칙을 구현하지는 않습니다. 차는 정해진 경로를 반복합니다. L로 도로를 비운 뒤 자유롭게 탐색할 수 있습니다.

## 날씨와 60fps 목표

- 비는 카메라 주변의 3D 빗줄기, 흐린 하늘과 안개, 유리창 물방울과 흐르는 물, 웅덩이 파문과 반사, 빗소리와 젖은 발소리로 표현합니다. 반사는 플레이어 발밑 높이를 기준으로 근사해 경사면에서 차이가 날 수 있습니다.
- 눈은 바람에 흩날리는 눈송이, 수목·차체·도로의 표면 방향별 적설, 노면 바퀴 자국과 발소리를 적용합니다. 플레이어 주변 48m 정사각형 안에서 발자국과 타이어가 눈을 누른 흔적을 기록하고 서서히 지웁니다. 날씨를 바꾸거나 멀리 이동하면 초기화됩니다.
- 60Hz에 해당하는 16.67ms 단위로 프레임 간격을 제어합니다. 실제 장면의 입체 경계로 그리기 범위를 거르고, 거리별 상세도와 반사 지도 분할 갱신, 그림자 재사용, 8m 단위 조명 목록, 안내 화면 캐싱을 사용합니다.
- 자동 조정은 약 0.6초 간격으로 작동합니다. 54fps 미만이 세 구간, 36fps 미만이 두 구간 이어지면 고화질 모드 해제, 경량 모드 전환, 3D 해상도 축소 순으로 조정합니다. GPU 시간의 95백분위가 16.67ms를 넘으면서 58fps 미만인 경우에도 네 구간 후 조정합니다. 36fps 미만에 GPU 시간이 25ms를 넘으면 경량 모드에 진입할 때 3D 해상도를 바로 70%로 줄입니다. 첫 프레임, 전체 지도, 100ms 넘는 창 이벤트는 판단에서 제외합니다.
- 경량 모드는 4배 MSAA와 비의 평면 반사를 끄고 도로 재질, 그림자 필터, 입자 수와 원거리 도형을 간소화합니다. 전용 메모리 4GiB 미만은 처음부터 경량 모드와 작은 텍스처를 사용합니다. F7로 기본 모드에 돌아가면 처음 지원된 MSAA와 100% 해상도를 복원합니다.
- 성능에 따라 3D 화면의 가로·세로를 85%, 70%, 60%, 50%까지 줄일 수 있습니다. 30fps 미만에서는 60%로 바로 내려갈 수 있습니다. 미니맵과 안내는 출력 크기를 유지합니다. 약 15초간 재상향을 보류한 뒤 59fps 이상과 GPU 시간 95백분위 10.5ms 이하가 12구간 지속되면 해상도를 한 단계 올립니다. GPU 측정이 꺼진 환경에서는 F7로 복원할 수 있습니다.

## 빌드와 검증

C++20, Win32, Direct3D 11, HLSL, WIC, GDI, waveOut을 사용합니다. Visual Studio C++ 데스크톱 개발 도구와 Windows SDK가 설치된 환경에서 **build.cmd**를 실행하면 됩니다. 실행과 빌드에는 인터넷 연결이나 외부 게임 엔진이 필요하지 않습니다. 빌드할 때 `assets/scene.hlsl`을 컴파일해 `assets/pipeline.bin`에 저장합니다. 원본이 바뀌거나 캐시가 없으면 실행 시 다시 컴파일합니다.

- `DongtanPlus.exe --test`는 지점 9곳의 충돌 경계와 내부 여부, 걷기와 달리기, 벽 충돌, 500m 제한, 날씨 변경과 렌더링을 검사해 `test-results.txt`에 기록합니다.
- `DongtanPlus.exe --shots`는 같은 검사와 함께 지점별 날씨 27장, 야간, 지도와 조작 화면을 `previews`에 저장합니다.
- `DongtanPlus.exe --perf`는 안내를 켠 1920×1080 숨김 창에서 맑음·비·눈 각각 준비 10프레임 후 같은 경로를 달리며 300프레임 측정합니다. `performance.txt`에 GPU 타임스탬프, CPU 제출 시간, 대기 포함 프레임 간격과 평균 fps를 기록합니다. 95백분위는 측정값의 95%가 그 이하인 시간입니다. 화면 표시 장치의 실제 주사율, 로딩이나 지점 전환 시간은 측정 대상에서 제외됩니다.
- `DongtanPlus.exe --tour-board`는 44초 시연 동선의 8개 구간에서 각각 시작·중간·끝 화면을 뽑아 `previews/frames` 아래에 저장합니다. `--tour-audio`는 동선과 소리만 만듭니다.
- `DongtanPlus.exe --tour`는 같은 경로를 초당 60프레임씩 그려 `previews/frames/walk.rgba`에 1920×1080 RGBA 영상 2,640프레임, `sound.pcm`에 48kHz 16비트 스테레오 소리를 저장합니다. **23GB 이상 여유 공간**을 권장합니다. 고정 시간으로 프레임을 기록하므로 이 출력 시간과 게임 속도 측정은 별개입니다. 영상 파일은 저장소에 포함하지 않습니다.
- `DongtanPlus.exe --study`는 `study.txt`에서 한 줄에 한 시점을 읽어 `previews/s-번호.png`를 만듭니다. 각 줄은 번호, 동쪽 위치(m), 북쪽 위치(m), 북쪽 기준 시계 방향 각도, 위를 보는 각도, 추가 높이(m), 날씨(0~2), 시간대(0~2), 경과 초 순입니다. 번호 100 미만은 안내 없음, 100~199는 전체 안내, 200 이상은 미니맵만 표시합니다.
- `qa\verify.cmd`는 빌드 도구로 추가 검사 프로그램을 만들어 9개 지점과 날씨 3종, 시간대 3종의 81개 조합을 확인합니다. 이동 경로 연결, 차량 간격, 발자국, 미니맵을 켜고 끈 화면의 픽셀 차이도 검사합니다. `qa\verify.cmd --gallery`를 실행하면 `previews/qa`에 3840×2160 장면 5장도 저장합니다. 검사 결과는 콘솔에 출력되며 로그와 실행 파일은 Git에서 제외합니다.
- `qa\motion.cmd`는 1920×1080 숨김 창에 미니맵을 표시하고, 9개 지점에서 시점을 한 바퀴씩 돌리며 걷기와 달리기를 수행합니다. 초저녁·낮·해 질 녘마다 비·눈·맑음 순으로 측정하며, 지점별로 준비 10프레임을 제외한 600프레임을 기록합니다. 총 5,400프레임의 결과는 `motion.txt`에서 볼 수 있습니다. `p99_ms`는 프레임 간격의 99백분위이며 `over_25ms`는 간격이 25ms를 초과한 횟수입니다. 재검사 결과를 저장하려면 명령 프롬프트에서 `qa\motion.cmd > motion.txt`를 실행하세요.

### 최적화 버전 측정 결과

RTX 5090에서 1920×1080, MSAA 4배, 안내 표시를 켠 상태로 측정한 결과입니다. 게임의 프레임 제한을 켜고 각 날씨에서 300프레임을 측정했습니다. 다른 PC와 실제 표시 환경에서는 차이가 날 수 있습니다.

| 날씨 | 평균 fps | GPU 처리 시간 95백분위 | 최장 프레임 간격 |
|---|---:|---:|---:|
| 맑음 | 59.997 | 4.43ms | 17.78ms |
| 비 | 59.998 | 5.25ms | 17.29ms |
| 눈 | 59.998 | 5.74ms | 17.95ms |

이전 버전에서는 미니맵을 켜고 이동 검사를 진행했습니다. 당시 9개 지점의 측정 시간 합계는 90.0004초였습니다. 평균 59.9998fps, 프레임 간격의 99백분위는 17.03ms, 최장 간격은 18.04ms였습니다. 이 검사의 날씨와 이동 동선은 위 표의 측정 조건과 다릅니다.

## 그래픽 자료

[Poly Haven의 CC0 자료](https://polyhaven.com/license)에서 재질과 4K 하늘을 가져왔습니다. [Island Tree 02](https://polyhaven.com/a/island_tree_02)와 [Jacaranda Tree](https://polyhaven.com/a/jacaranda_tree)의 잎 텍스처를 사용해 C++에서 나뭇가지 이미지를 구성합니다. [Kloofendal 38d Partly Cloudy Puresky](https://polyhaven.com/a/kloofendal_38d_partly_cloudy_puresky)는 낮, [Qwantani Dusk 2](https://polyhaven.com/a/qwantani_dusk_2_puresky)는 해 질 녘과 초저녁의 하늘에 사용했습니다.

가로수 줄기와 가지, 잎의 분포에는 [Tree Small 02](https://polyhaven.com/a/tree_small_02)와 [Island Tree 02](https://polyhaven.com/a/island_tree_02)를 축소·변형한 두 단계 상세도의 데이터를 사용했습니다.

점포와 사무실을 연출하는 실내 환경 자료는 [phone_shop](https://polyhaven.com/a/phone_shop), [comfy_cafe](https://polyhaven.com/a/comfy_cafe), [warm_restaurant](https://polyhaven.com/a/warm_restaurant), [decor_shop](https://polyhaven.com/a/decor_shop), [gear_store](https://polyhaven.com/a/gear_store), [newman_lobby](https://polyhaven.com/a/newman_lobby), [witsand_woolshop](https://polyhaven.com/a/witsand_woolshop), [hotel_room](https://polyhaven.com/a/hotel_room), [billiard_hall](https://polyhaven.com/a/billiard_hall), [cinema_lobby](https://polyhaven.com/a/cinema_lobby)입니다. 편의점 파노라마(`corner_market.png`), 포스터 모음(`dongtan-posters.png`), 가상 성인 얼굴 모음(`residents.png`)은 이 프로젝트용으로 생성한 이미지입니다. 모든 실내는 창문을 통해 보이는 시각 효과입니다.

[Mint](https://mint.gg/free-3d-models)에서 제공하는 CC0 승용차, 자전거, 스쿠터, 배달 오토바이 아홉 종은 원본 GLB에서 정점과 인덱스, 재질 지도를 추출해 배치했습니다. 차체의 방향과 크기는 이 장면에 맞췄습니다. 차종과 번호판은 해당 장소의 실차를 식별하는 자료가 아닙니다.

`assets/surfaces`의 파일명 맨 앞 두 자리는 아래의 번호입니다. 뒷자리 0은 색상, 1은 노멀 맵, 2는 차폐·거칠기·금속성 맵입니다. 모델 번호에서 12를 뺀 값이 `assets/body숫자.bin`의 숫자입니다.

| 번호 | 용도 | 원본 |
|---|---|---|
| 00 | 아스팔트 02 | [asphalt_02](https://polyhaven.com/a/asphalt_02) |
| 01 | 아스팔트 04 | [asphalt_04](https://polyhaven.com/a/asphalt_04) |
| 02 | 붉은 벽돌 | [red_brick](https://polyhaven.com/a/red_brick) |
| 03 | 석축 | [stone_wall](https://polyhaven.com/a/stone_wall) |
| 04 | 풀밭 | [grass_ground](https://polyhaven.com/a/grass_ground) |
| 05 | 목재 판재 | [wood_planks](https://polyhaven.com/a/wood_planks) |
| 06 | 거친 콘크리트 | [rough_concrete](https://polyhaven.com/a/rough_concrete) |
| 07 | 회색 회벽 | [grey_plaster_03](https://polyhaven.com/a/grey_plaster_03) |
| 08 | 골강판 | [corrugated_iron_03](https://polyhaven.com/a/corrugated_iron_03) |
| 09 | 나무껍질 | [tree_bark_03](https://polyhaven.com/a/tree_bark_03) |
| 10 | 인도 포장 | [concrete_pavers_02](https://polyhaven.com/a/concrete_pavers_02) |
| 11 | 자갈 바닥 | [rocks_ground_01](https://polyhaven.com/a/rocks_ground_01) |
| 12 | 은색 세단 | [silver-sedan-car](https://mint.gg/free-3d-models/silver-sedan-car) |
| 13 | 검은 세단 | [black-sedan-car](https://mint.gg/free-3d-models/black-sedan-car) |
| 14 | 미니밴 | [minivan](https://mint.gg/free-3d-models/minivan) |
| 15 | 흰색 승용차 | [white-car](https://mint.gg/free-3d-models/white-car) |
| 16 | 회색 크로스오버 | [gray-crossover-suv](https://mint.gg/free-3d-models/gray-crossover-suv) |
| 17 | 흰색 SUV | [white-suv](https://mint.gg/free-3d-models/white-suv) |
| 18 | 실용 자전거 | [classic-roadster-bicycle](https://mint.gg/free-3d-models/classic-roadster-bicycle) |
| 19 | 건물 외장재 | [concrete_tile_facade](https://polyhaven.com/a/concrete_tile_facade) |
| 20 | 민트색 스쿠터 | [mint-green-retro-scooter](https://mint.gg/free-3d-models/mint-green-retro-scooter) |
| 21 | 눈길 | [asphalt_snow](https://polyhaven.com/a/asphalt_snow) |
| 22 | 배달 오토바이 | [delivery-motorcycle-with-box](https://mint.gg/free-3d-models/delivery-motorcycle-with-box) |
| 23 | 광장 포장 | [concrete_pavement_03](https://polyhaven.com/a/concrete_pavement_03) |

## 자료와 사용 범위

자료 확인일은 2026년 12월 17일입니다.

- 도로·보행로·정류장과 일부 건물 보정 정보는 [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright)의 자료를 변환했습니다. 공개판의 `assets/streets.map`과 `assets/district.bin`은 도로·보행 경로 등에서 만든 데이터입니다. 해당 데이터에는 [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/)이 적용됩니다.
- 로컬 원본의 건물은 [행정안전부 주소기반산업지원서비스](https://business.juso.go.kr/) 원자료를 이용한 [전국 건물 도형 v2, 2026.1](https://www.arcgis.com/home/item.html?id=b2c7a37bac8d4e40a85435b3f3d96d05)을 참고했습니다. 건물 자료 기준은 2026년 7월입니다. 제공자가 해외에서 오프라인 사용을 위한 내보내기를 금지하므로 이 데이터가 포함된 프로그램은 국내 로컬 환경용으로 준비했습니다.
- 지형 출처는 [Copernicus DEM GLO-30](https://dataspace.copernicus.eu/explore-data/data-collections/copernicus-contributing-missions/collections-description/COP-DEM)입니다. 원본 타일은 [AWS 공개 데이터 저장소](https://registry.opendata.aws/copernicus-dem/)에서 받았습니다.

> produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.
