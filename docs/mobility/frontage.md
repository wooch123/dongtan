# 동탄문화센터로 상가 진입부

[구획표](districts.md) G43 남쪽 도로에서 2026년 6월 네이버 거리뷰의 [동쪽 사선](https://map.naver.com/p?c=16,0,0,2,adh&p=r4Ob7_FxDWuxhoQogFhLJw,-42,-11,65,Float), [맞은편](https://map.naver.com/p?c=16,0,0,2,adh&p=YCPqCPywOIw5NKMOXA8EBQ,-13,-9,65,Float), [서쪽 사선](https://map.naver.com/p?c=16,0,0,2,adh&p=uVfSWfkrpzLXmVAfmXgleg,10,-9,65,Float)을 대조했다. 세 시점에서 입구 사이에 식재가 보이고 두 건물의 차량 통로가 분리된다. 기존 화면에서는 연석과 붉은 띠, 노란 유도선이 두 입구를 가로질렀다.

|건물|동탄문화센터로 쪽 관찰|A와 B가 맞춘 외벽 기준 모델|
|---|---|---|
|53 제일프라자|남면 우측 끝에 OUT과 IN이 나란히 있고 그 앞에서 보도가 낮아짐|서쪽에서 동쪽으로 87.5%, 폭 약 5.4m|
|50 아시아프라자|남면 좌측 높은 개구부, 양옆의 턱과 정원, 그 오른쪽에 계단이 이어짐|서쪽에서 동쪽으로 10%, 폭 약 5.5m|

원본 지도의 건물 면에 수직인 선과 도로 경계가 만나는 점으로 진입부를 정한다. 보도는 연석을 따라 너비를 유지하고 벽까지 남은 거리는 진입로가 흡수한다. 보행 띠가 차량 포장과 만나는 부분을 평탄하게 잇고 양끝에서 연석 높이를 복구한다. 배수구와 포장 모듈은 시뮬레이션용 근사다. 공개 지도는 기존 보도 처리를 유지한다.

차량이 실제로 램프를 내려가 주차하고 출차하는 곳은 [남광장 지하주차장](garage.md)이다. 상가의 이번 범위는 도로에서 외벽 입구까지다. 외부 거리뷰로 볼 수 없는 지하 구조나 실제 통행 가능 여부는 확정하지 않았다.

`qa\mobility\check.cmd`에서 연석, 도로 경계와 보행선 3개를 양방향으로 검사한다. 통합 후 `build\mobility.exe --frontage`로 건물 문턱 앞부터 연석까지 차량 통로와 양 차로 사이의 고정 장애물도 검사한다. A 단독 브랜치의 이전 가로수 배치가 남은 경우 통합 검사에서 걸린다.

## 동탄중심상가1길 남측 일방통행 구간

2026년 6월 네이버 거리뷰에서 도로를 따라 여러 지점으로 이동한 뒤 좌우 벽면을 대조했다. 이면도로 진입부는 큰길의 붉은 띠와 분리했다. 도로 쪽 낮은 턱과 건물 쪽 배수구를 각각 만들며, 차량 진입부와 겹치는 노상주차 구획은 차와 구획선 모두 비웠다. 차량 통행 방향은 표기가 읽힐 때만 판단한다.

|방면과 건물|관찰 지점|반영 내용|
|---|---|---|
|북향 41 워터밸리, 47 센타프라자|[두 건물 사이](https://map.naver.com/p?c=16,0,0,2,adh&p=nz-UunQtH03GaTDh7CKGCQ,168,-8,75,Float) · [서쪽에서](https://map.naver.com/p?c=16,0,0,2,adh&p=8u-S9Ju6nFkio0Qgkq-lpQ,144,-9,70,Float)|서로 마주 보는 측단에 넓은 차량 출입구 두 개. 워터밸리는 붉은 벽돌, 센타프라자는 짙은 회갈색 포장으로 구분한다.|
|남향 34 동탄프라자, 32 월드프라자|[와플촌과 정관장](https://map.naver.com/p?c=16,0,0,2,adh&p=v36GfNowoWOecoX_vc9riw,19,-9,42,Float) · [옆 건물 지하주차장](https://map.naver.com/p?c=16,0,0,2,adh&p=Pd5QBHhBwvsdlbSKY179VA,-13,-6,40,Float)|차단기가 각각 하나 보이는 좁은 진입부 두 개. 회색 포장과 낮은 연석을 각각 별도 배치한다.|
|남향 39 동탄반석로 130|[드림프라자 표기](https://map.naver.com/p?c=16,0,0,2,adh&p=8u-S9Ju6nFkio0Qgkq-lpQ,-32,-3,52,Float) · [반대 사선](https://map.naver.com/p?c=16,0,0,2,adh&p=irpO2JngPQyT6fSB_0ci7A,16,-10,70,Float)|초록색 매장 동쪽 차량 입구 앞에서 보도 포장을 전환한다. 건물의 등록 명칭은 이 표기만으로 변경하지 않는다.|

폭과 벽면상 상대 위치는 현장 사진 비례에 따른 모델 값이다. 건물 사이 실제 간격과 원본 외곽선 간격이 다른 곳은 각 건물 입구를 기준으로 낮춤부를 나눈다.

### 월드프라자 동쪽 보행 골목

[골목 입구](https://map.naver.com/p?c=16,0,0,2,adh&p=ivNeOfWNUfKGxWNVjMOKlw,-8,-9,80,Float)와 [도로 진행 방향](https://map.naver.com/p?c=16,0,0,2,adh&p=wh67hjZAPTn35NN96ueojg,83,-11,80,Float)에서 2026년 6월 기준 양쪽 보도를 잇는 횡단보도, 낮은 턱과 유도 블록, 짙은 색 진입 방지 말뚝을 확인했다. 공개 도로 1081과 보행 경로 1383이 만나는 곳에서 동쪽 골목 중심으로 횡단부를 맞췄다. 양방향으로 걷고, 횡단 후 양옆 점포로 이동할 때와 각 보도에서 골목으로 들어갈 때 모두 통로가 비어 있는지 검사한다.

### 다은 동쪽 횡단보도와 상가 사이 보행로

[2026년 6월 보행로를 바라본 장면](https://map.naver.com/p?c=16,0,0,2,adh&p=RpNZ28Uhab6ztQBkrJZB1w,94,-11,78,Float)과 [북쪽 골목](https://map.naver.com/p?c=16,0,0,2,adh&p=O_0Ap3sr74x4Nq7ORisKFw,139,-11,76,Float), [남쪽 모서리](https://map.naver.com/p?c=16,0,0,2,adh&p=zZ22epav91oRgfZTMLjGbw,44,-10,76,Float)을 비교했다. 횡단보도 끝에서 낮은 턱과 청색 말뚝 사이를 지나 회색 판석으로 이어진다. 두 곳의 식재대를 중심에 두고 양쪽으로 걸을 수 있다. 공용 보행선 1460을 기준으로 원본 건물 24의 북서 모서리를 피해 첫 화단 전에 완만하게 방향을 바꾼다. 말뚝 간격과 포장 폭, 화단 크기는 장면과 보행 여유를 이용한 추정치다.

### 다은 지상주차장 동쪽 골목

[2026년 6월 서면 정면](https://map.naver.com/p?c=16,0,0,2,adh&p=zXFYfvIwiKv9o0mQt5lywg,86,-9,79,Float)과 [북쪽 사선](https://map.naver.com/p?c=16,0,0,2,adh&p=kx5lSeaEwrvx5Grr-RW_-A,128,-8,77,Float)에서 호텔벨라 입구 아래 왼쪽 OUT, 오른쪽 IN, 검정과 노랑이 반복되는 문턱, 끊긴 노란 선을 확인했다. [호텔 공식 안내](https://www.hotelbella.store/)의 노작로 147 돌모루프라자와 현장 표기를 대조했다.

14번 서면은 북단에서 16%, 폭 5.6m를 모델 기준으로 사용한다. 옆 상점의 출입 턱과 차량 통로가 구분되도록 하고 도로 경계가 꺾이는 지점에서 실제 경계 선분마다 벽에서의 이격을 구한다. 도로와 건물 사이의 전체 거리는 원본 지도에 따른다. 사진에서 보이는 깊이와 같다고 가정하지 않는다.

### 유정프라자와 다은 동쪽 노상주차

[2026년 6월 서면 전경](https://map.naver.com/p?c=16,0,0,2,adh&p=keS-rhD0bp7IiYW_2xzCtQ,55,-12,77,Float), [주차장 표기와 우측 계단](https://map.naver.com/p?c=16,0,0,2,adh&p=0xJJjGGd4Pzq3Zan7gpHRg,108,-9,80,Float), [모서리](https://map.naver.com/p?c=16,0,0,2,adh&p=AnrYMrWBQafCx0VjJMcoQw,128,-10,76,Float)를 대조했다. [숙박업 등록 주소](https://db114.kr/place/culture/view/C27_5530000_5770000-201-2009-00002)와 일치하는 24번 서면의 남쪽 끝에 HOTEL ICON 주차장 표기가 보인다. 서면 북쪽에서 89% 지점, 폭 약 3.7m로 B와 맞췄다. 하이빌 표기 옆 계단은 별도 보행 공간으로 구분한다. 낮은 진입 턱, 오른쪽 황색 유도선, 어두운 바닥과 원형 덮개, 점포 앞 좁은 석재 띠를 반영했다. 원본 건물과 도로 사이 간격은 유지했다. 내부 회전 방식과 주차 허용 대상은 미확인이다.

[횡단보도에서 남쪽](https://map.naver.com/p?c=16,0,0,2,adh&p=RpNZ28Uhab6ztQBkrJZB1w,-137,-14,88,Float), [주차 열 정면](https://map.naver.com/p?c=16,0,0,2,adh&p=aqCijwdT7jvoBhPhLesuzQ,-83,-16,84,Float), [남쪽에서 북쪽](https://map.naver.com/p?c=16,0,0,2,adh&p=AnrYMrWBQafCx0VjJMcoQw,-16,-15,85,Float)을 대조했다. 차단기가 있는 지상 주차장의 52면과 별도로 보도 쪽에 직각 주차 열, 정지턱, 입구 쪽 흰색 빗금, 빨간 탄력봉이 있다. 횡단보도와 코너를 비우고 6면을 배치해 중간 두 칸을 비웠다. 주차 열 전체의 공식 면수와 실측 치수는 확인하지 못했다. 탑차와 SUV 등의 위치는 관찰한 시점의 예시다.

### JO프라자 북서 모서리

[2026년 6월 호텔애니콜 주차장](https://map.naver.com/p?c=16,0,0,2,adh&p=JzB1_AHTy7LGmHK5bLHcXg,80,-6,85,Float), [도로가 꺾이는 방향](https://map.naver.com/p?c=16,0,0,2,adh&p=ItmG3HmYPnfMGC5FOvUQeQ,103,-9,83,Float), [골목을 향한 시선](https://map.naver.com/p?c=16,0,0,2,adh&p=ox7d1gjyXBzWMRwz_kLgbg,96,-6,83,Float)에서 주차장, 7080 표기, 짬뽕집과 주상복합 사이 보행 통로의 순서를 확인했다. [숙소 주소](https://www.yeogi.com/domestic-accommodations/317)도 대조했다. 서쪽 벽 북단에서 10.5%, 입구 폭 3.7m로 추정했다. 차도 끝에 회전 공간을 확보하고 진입로와 나란한 골목 횡단부를 따로 낮췄다. 말뚝과 탄력봉은 보행 통로와 차고 사이를 구분한다. 통과 검사 범위는 지상 진입로와 입구 문턱까지다.

### 동탄문화센터로 서해더블루 서측

[2026년 6월](https://map.naver.com/p?c=16,0,0,2,adh&p=45U5iS41V4JMkR-ixHLX3A,63,-2,83,Float)과 [2024년 12월](https://map.naver.com/p?c=16,0,0,2,adh&p=-nh_MQ4H8xYYcec2KVcZug,66,-3,75,Float)의 같은 면에서 왼쪽 OUT, 오른쪽 IN, 진입부 가로 흰색 7줄과 보도 유도 블록을 확인했다. 44번 서쪽 짧은 벽 북쪽에서 38% 지점, 폭 6.4m로 B와 맞췄다. [북서쪽에서 본 모습](https://map.naver.com/p?c=16,0,0,2,adh&p=Tzq70R200FhDLmcpdUlzWg,127,-4,50,Float)과 [남서쪽에서 본 모습](https://map.naver.com/p?c=16,0,0,2,adh&p=45U5iS41V4JMkR-ixHLX3A,41,6,54,Float), [겨울 시점](https://map.naver.com/p?c=16,0,0,2,adh&p=9h9xB0PgWE3qp0CFH2UZRg,116,-3,70,Float)에서 동일하이빌과 서해더블루 사이의 별도 차량 통로와 횡단 표시도 확인했다. 진입부와 양쪽 난간까지만 반영했다. 안쪽 건물의 지하 연결과 실제 종점은 확인하지 못해 차고로 집계하지 않았다.

`build\mobility.exe --daeun`은 주차장 내부와 노상주차 열, 표지 기둥 옆 통로, 두 빈 구획의 차체 여유, 동쪽 식재대 양옆 보행을 검사한다. `--frontage`는 원본 지도에서 22곳을 검사한다. 동탄중심상가1길 횡단보도와 차로, 양쪽 연석 경계도 포함한다.

### 동탄중심상가1길 북쪽 구간

2026년 6월 네이버 거리뷰의 양방향 화면에서 차량용 개구부와 매장 출입구, 인접 계단을 구분했다. 방향은 원본 외곽선을 따라 정하고 차로 중심은 그 면의 시작점부터 잰 비율로 표시했다. 폭, 포장 구간, 이격과 색상은 사진에서 추정한 값이다. 건물별 주차 가능 대수, 단지 안의 회전 방식과 차량 통행 허용 방향까지는 확인하지 못했다.

| 건물 | 측정 방향 | 중심 | 폭 | 판독 근거 |
|---|---|---|---|---|
| 타래프라자 | 남면 서→동 | 87% | 3.9m | [한우 식당 오른쪽과 붉은색 외벽 사이](https://map.naver.com/p?c=16,0,0,2,adh&p=U6SgEOjJCu1pnTiD7FKL6g,-4,-7,80,Float)에서 차로 옆 계단 제외 |
| 프라임빌딩 | 북면 동→서 | 87% | 3.7m | [COZY 표지 아래](https://map.naver.com/p?c=16,0,0,2,adh&p=U6SgEOjJCu1pnTiD7FKL6g,177,-6,80,Float)의 회색 진입판 |
| 광장타워 | 북면 동→서 | 13% | 3.7m | [지하 주차장 표기](https://map.naver.com/p?c=16,0,0,2,adh&p=h73rn_WaJJBZQsLjiNdH9g,177,-6,80,Float)와 낮은 경고 띠, 인접 진입부와의 간격 |
| 원영빌딩 | 남면 서→동 | 87% | 3.6m | [정면](https://map.naver.com/p?c=16,0,0,2,adh&p=60rufklh7S9ndurTuaHwaw,15,-6,65,Float), [측면](https://map.naver.com/p?c=16,0,0,2,adh&p=60rufklh7S9ndurTuaHwaw,42,-5,74,Float), [2024년 12월의 같은 위치](https://map.naver.com/p?c=16,0,0,2,adh&p=tV9P6-4-a-g_x0AyNiniVg,15,-6,65,Float)에서 붉은 포장과 오른쪽 단차 비교 |

타래프라자 앞은 원본에서 공터처럼 넓었고 맞은편에서는 차도와 건물 사이가 지나치게 좁았다. 두 교차로의 접속부를 남기고 중간 구간의 연석과 아스팔트 경계, 노상주차 위치와 일방통행 표시를 같이 옮겼다. [북측 상가 사이 통로](https://map.naver.com/p?c=16,0,0,2,adh&p=F1JOHjqr2AT22nYba-BVGQ,-4,-7,80,Float)에서 [맞은편 보행로](https://map.naver.com/p?c=16,0,0,2,adh&p=F1JOHjqr2AT22nYba-BVGQ,177,-6,80,Float)로 이어지는 횡단보도, 회색과 밝은 색 바닥 패턴, 점자블록과 말뚝을 추가했다. 차고와 건물 사이 통행로를 막는 주차 칸은 생성하지 않는다.

### 메타폴리스로와 파라곤Ⅱ

- [파라곤Ⅱ 출입구](https://map.naver.com/p?c=16,0,0,2,adh&p=JzB1_AHTy7LGmHK5bLHcXg,-36,-4,80,Float)와 [맞은편 주차 열에서 본 방향](https://map.naver.com/p?c=16,0,0,2,adh&p=kx5lSeaEwrvx5Grr-RW_-A,-39,-3,65,Float)은 2026년 6월 촬영이다. 동탄중심상가1길에서 북쪽으로 진입한다. 남쪽 외벽의 가장 안쪽 면 중앙, 폭 약 7.2m다. 애니콜 옆 횡단보도에서 중앙 정산 설비, 입구의 황흑색 감속판과 양방향 화살표로 이어지도록 구성했다. 돌출된 양쪽 벽은 B에서 창을 정리했다.
- 스타프라자는 [2025년 10월](https://map.naver.com/p?c=16,0,0,2,adh&p=4k2TR7gChhrLjpIteulEYg,74,-4,68,Float)과 [2024년 12월](https://map.naver.com/p?c=16,0,0,2,adh&p=FoHA1Ypc3APQOSH9W4YlRg,88,-5,77,Float) 화면 모두 서쪽의 북단에 차고가 보인다. 북쪽 끝에서 남쪽으로 16%, 폭 약 6.2m로 잡았다. 보도 위 흰색 줄무늬와 중앙 분리 설비, 남쪽 상점 앞의 보도 경계를 구분했다.
- 신라스테이는 [2025년 10월](https://map.naver.com/p?c=16,0,0,2,adh&p=ghcd-vtm9QSC4mnpJnPPPg,114,-3,62,Float), [2024년 12월](https://map.naver.com/p?c=16,0,0,2,adh&p=mmls0Dq-G-4S6WKhgOAvVg,120,-4,80,Float)을 확인했다. 서쪽 면 북단에서 13%, 폭 약 5.8m의 진입부에 흰색 줄무늬를 반영했다. 중앙 정산 설비는 사진에서 확인되지 않아 두지 않았다.

세 차고의 외벽, 정산 설비와 접근로는 외부에서 보는 범위로 한정했다. 파라곤Ⅱ와 스타프라자는 차단기를 닫힌 상태로 표현한다. 작동하는 입출차는 남광장 지하주차장에 있다. 두 차고에서 중앙 설비를 중심으로 양쪽 차로의 반경 1.03m 여유를 별도로 검사한다. 점포 유리벽과 수목까지 포함하는 `--frontage` 검사는 건물 작업 `34c27fc`와 서쪽 후속 변경을 포함하는 통합본에서 실행한다.

### 동탄중심상가1길 서편

2026년 6월 촬영한 양쪽 상가의 사진을 네이버지도 일반 지도와 위성 지도로 교차 확인했다. 방향은 도로에서 건물을 바라보는 기준이다. 주차장 표지나 진입 형태가 확인된 면 위주로 모델링했다.

- [동탄미래도프라자와 한솔프라자 사이](https://map.naver.com/p?c=16,0,0,2,adh&p=srhB0me_PBPB6ZfAQPzoWg,177,-6,80,Float)에서 P 표지와 차단기까지 이어지는 좁은 차량 통로를 확인했다. 미래도 북면의 서쪽 끝에서 2.05m 더 간 지점을 중심으로 폭 3.4m를 확보했다. 두 건물이 약 4.1m 떨어져 있어 차고를 일반 점포에 배정하지 않고 별도로 검사한다. 바닥은 차단기 앞의 밝은 회색 포장과 원형 덮개만 반영했다.
- [한솔프라자](https://map.naver.com/p?c=16,0,0,2,adh&p=vOC-j1QZEv15fFa5Hz5Www,177,-6,80,Float)의 서쪽 셔터는 앞서 본 두 건물 사이의 차로와 구분된다. 북면 동쪽에서 86%, 개구 폭 약 3.0m로 잡았다. 벽돌색 마당과 밝은 원판을 표현했다. 정지 화면만으로 원판의 회전 여부는 판단하지 않았다.
- [엔터프라임](https://map.naver.com/p?c=16,0,0,2,adh&p=mWCRykysOlk8PhhYl10V1Q,-4,-8,80,Float)은 남면 서쪽에서 87%, 폭 약 3.5m 구간이다. 건물명과 주차장 명판이 같은 화면에 보인다.
- [동탄반석로 134](https://map.naver.com/p?c=16,0,0,2,adh&p=CtjxrqOhMuDkC9wX16xiWw,177,-6,80,Float)는 약국 왼쪽에 출구와 입구가 나란히 있다. 북면 동쪽에서 20%, 합계 폭 약 6.4m로 추정했다. 가운데에 노란 정산 설비를 배치하고 출구에만 차단기 막대를 표현했다.

폭, 재료, 턱 깊이, 도로와의 이격은 사진과 원본 지도에서 추정한 값이다. 입구 이후 경사로의 종점과 내부 수용 면수는 확인하지 않았다.

### 동탄반석로 쪽 횡단보도

네이버 거리뷰 [서쪽 끝 접근](https://map.naver.com/p?c=16,0,0,2,adh&p=mWCRykysOlk8PhhYl10V1Q,-92,-8,80,Float)과 [모서리](https://map.naver.com/p?c=16,0,0,2,adh&p=RCa3TzM-WS4ZXV_eN14Piw,-92,-8,80,Float)는 2026년 6월이다. 카카오맵 로드뷰의 [같은 횡단보도](https://map.kakao.com/?panoid=1214774967&pan=267.4&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW), [엔터프라임 쪽 노면](https://map.kakao.com/?panoid=1214774960&pan=274.7&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW), [두 상가 사이 통로](https://map.kakao.com/?panoid=1214774947&pan=188&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)는 2026년 9월 촬영으로 표시됐다. 두 서비스에서 서단 횡단보도와 보도 점자블록, 주차선 위치를 비교했다. 서쪽 끝의 직진 화살표를 우회전으로 교체하고 횡단표시, 정지선, 양쪽 보도 턱과 말뚝을 배치했다. 카카오맵 로드뷰에서 읽히는 ‘여성안심’ 글자와 황색 테두리를 추가했다. 환승시설이나 별도 지정구역 범위는 추정하지 않았다.

## 메타폴리스로 북측과 동탄반석로

아래 비율은 원본 건물의 해당 벽을 따라 잰 모델 중심이다. 폭과 연석 안쪽 포장 깊이는 사진을 참고한 추정이다. 건물 윤곽과 길 건너에서 본 간격이 다른 경우에도 원본 건물 위치를 유지했다.

| 건물과 벽 방향 | 중심과 개구 폭 | 길에서 확인한 요소 |
|---|---|---|
| 서해더블루 동면 남→북 | 78%, 6.6m | [2025년 10월 서남쪽](https://map.naver.com/p?p=HLOuNDctiqTVwca1ldXfRA,-128,-6,80,Float)과 [카카오 로드뷰](https://map.kakao.com/?panoid=1214774732&pan=270&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)의 검은 Spes Parking, 두 차단기 앞 회색 블록과 노란 점선. 옆 차고의 흰색 띠는 이 앞까지 연장하지 않았다. |
| 트라이엄프 동탄 동면 남→북 | 12.5%, 첫 구획 폭에서 양쪽 기둥 제외 | [2025년 10월 정면](https://map.naver.com/p?p=HLOuNDctiqTVwca1ldXfRA,-90,-7,80,Float)에서 왼쪽 OUT과 오른쪽 IN, 횡단로의 흰색 띠 여덟 줄과 원형 뚜껑, [차도 쪽](https://map.naver.com/p?p=HLOuNDctiqTVwca1ldXfRA,-83,-18,80,Float) 마름모를 확인했다. 두 개구가 보도에서 만나는 한 쌍을 한 진입부로 센다. |
| 센트럴S타운 동면 남→북 | 16%, 6.8m | [2025년 10월 주차장입구](https://map.naver.com/p?p=QEl6U4FM6AxT6FI_2pzMpg,-127,-10,80,Float) 표기, 회색 포장과 사각 덮개, 오른쪽 검은 말뚝과 차도 점선. |
| 하이페리온 남면 서→동 | 69%, 3.8m | [2026년 8월 다비치 오른쪽](https://map.naver.com/p?p=Uf_0kghgCdn-MoPA-xhv6w,0,-7,80,Float)과 [카카오 로드뷰](https://map.kakao.com/?panoid=1214774421&pan=0&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 확인한 OUT 전용 통로, 보도 사이 흰색·노란색 띠와 굽은 유도선. |
| 하이페리온 서면 북→남 | 9%, 3.8m | [2026년 6월 동물의료센터 아래](https://map.naver.com/p?p=0A3Ks_2vobJVpOEYa0FW-g,64,-5,80,Float)에는 왼쪽 차단기와 희미한 황백색 포장이 보인다. [오른쪽 넓은 공간](https://map.naver.com/p?p=0A3Ks_2vobJVpOEYa0FW-g,93,-6,80,Float)은 줄로 막혀 있어 차량 진입부로 만들지 않았다. |
| 지웰 에스테이트 서면 북→남 | 84%, 7.0m | [2026년 6월 동쪽](https://map.naver.com/p?p=rah_zyVayUxoD7c_iTVPFg,103,-6,65,Float) 출입문 옆 흰 보행 횡단 표시, 왼쪽 검은 말뚝과 도로 뚜껑, [남동쪽](https://map.naver.com/p?p=rah_zyVayUxoD7c_iTVPFg,127,-4,60,Float) 차량 유도선. |
| 센트럴시티 서면 북→남 | 14%, 7.0m | [2026년 6월 정면](https://map.naver.com/p?p=3yKP8pUFaJ_3zLn4LdDbew,90,-4,69,Float)에서 밝은 격자 포장과 배수구, 말뚝, 차도 중앙 뚜껑을 확인했다. [옆 건물 사이 차단기](https://map.naver.com/p?p=3yKP8pUFaJ_3zLn4LdDbew,65,-10,65,Float)와 황백색 띠는 이 건물 차고 앞의 포장이 아니다. |

전면 도로의 기존 주차 차량 중 서해더블루 접근로를 막던 한 대를 같은 줄에서 남쪽으로 6.45m 이동했다. 이 값은 모델 안의 간섭 해소 거리다. 이동량을 실측치로 사용하지 않는다. 통로별 검사는 입구의 폭과 외벽까지의 경로, 8mm 연석과 양옆 원복 높이, 횡단 보행, 차량 중심에서 반경 1.03m의 장애물 여부를 확인한다. 상가 내부에서 운행하는 차량은 추가하지 않았다. 4대 동시 운행은 [남광장 지하주차장](garage.md)에서 확인할 수 있다.

## 동탄문화센터로 71번지 일대 서측 보도와 양방향 차로

2026년 6월 네이버 거리뷰에서 [연세프라자 모서리](https://map.naver.com/p?p=h34SnHbi-5xjb1k1ZkXPIQ,-104,-7,80,Float)와 [북측 교차로](https://map.naver.com/p?p=Tzq70R200FhDLmcpdUlzWg,-10,-7,80,Float), [동진프라자 정면](https://map.naver.com/p?p=pciCasRUej7WgbTursSf8g,-103,-23,95,Float), [거산프라자 앞](https://map.naver.com/p?p=dMHJHrWciHtDydty8NgYJA,-76,-10,87,Float)과 [북쪽을 향한 시야](https://map.naver.com/p?p=dMHJHrWciHtDydty8NgYJA,-43,-5,76,Float)를 대조했다.

- 거리뷰에는 건물과 한 줄짜리 노란 중앙선 사이에 차로 하나, 빗물받이와 회색 블록 보도가 있다. 점자블록은 가로수보다 건물 쪽이다. 원본에서는 거산프라자 외벽과 연석이 일부 겹쳤고 동진프라자 앞 보도 위치도 대부분 차도였다.
- 원본 건물 외곽과 도로 양끝의 연결점은 유지했다. 중간 차로를 동쪽으로 옮기고 같은 단면에서 양쪽 연석, 노면, 차선, 보행 동선, 차량 주행 경로를 계산한다. 반대편 서해더블루의 횡단부 두 곳도 새 연석을 기준으로 연결한다. 거산프라자 쪽의 흰 마름모, 두 원형 덮개와 동진프라자 쪽 배수구를 반영했다. 거리뷰로 확인할 수 없는 정확한 경계와 간격은 추정값이다.
- `--frontage`에서 보도 양방향 각각 세 줄로 5,700걸음, 양방향 차량이 따라가는 곡선에서 길이 4.90m와 폭 2.06m의 시험 차체를 확인한다. 도로 양끝의 교차로는 구간 내부의 차로 폭 통계에서 제외한다. 첫 작업은 연석부터 외벽 앞까지다. 아래 재조사에서 35·42·48번 차고의 소속과 벽면을 다시 확인해 통합했다.

## 메타폴리스로 남측 상가 앞 보행선과 노면 표시

[상가별 조사 기록](street-survey.md)과 2026년 8월 네이버 거리뷰의 [거성프라자 앞](https://map.naver.com/p?p=KaUh005tj5pfC0eTirJO7Q,179,-10,75,Float), [디앤씨빌딩 앞](https://map.naver.com/p?p=cLaaSk7Qgqj5s30puEXY_g,180,-15,64,Float), [두 차고 정면](https://map.naver.com/p?p=Uf_0kghgCdn-MoPA-xhv6w,181,-8,52,Float), [천년프라자 서측](https://map.naver.com/p?p=6S87hyY3xXZ9lnfS0dJfYw,192,-15,60,Float)과 [맞은편 카카오 로드뷰](https://map.kakao.com/?panoid=1214774421&pan=179&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)를 대조했다.

- 원본 연석을 따라 가로수 안쪽에 회색 포장과 황색 유도선을 연결했다. 붉게 포장된 곳은 차도 가장자리다. [노면의 야간 표기](https://map.naver.com/p?p=gmwFRX4jtROZDxSUl7mNKQ,132,-6,31,Float)를 읽고 18시부터 22시까지의 숫자와 테두리를 그렸다. 이는 촬영 시점의 그림이고 현재 주차 가능 여부는 확인하지 않았다. 수풀에 가린 주간 숫자는 보류했다.
- 디앤씨빌딩 서쪽과 천년프라자 동쪽의 통로 앞에서 붉은 포장을 끊고 황색 점선으로 이었다. 양쪽 건물 폭에 따라 포장의 양 끝을 정했고, 보도 안쪽 유도선과 연석 사이의 3.43m는 모형에 적용한 추정값이다. 원본에서만 이 구간에 상시 배치된 차량 아홉 대를 뺐다.
- 보행선 세 줄을 양쪽으로 걸어 보고 차도 가장자리와 점선 구간의 주차 차량 겹침을 검사한다. 이번 범위는 연석을 따라 난 보도와 차로다. 차고 쪽으로 꺾어 들어가는 경로와 외벽, 수목, 분리대, 보도 난간은 별도 대조 대상이다.

## 북광장 동탄중심상가2길 서쪽 입구에서 수성프라자 모서리까지

2026년 6월 네이버 거리뷰에서 [신한은행 모서리](https://map.naver.com/p?p=ME3_ek99HKzeiXqAx6lPuw,113,-8,78,Float)부터 [리더스프라자 앞](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,114,-10,80,Float), [씨티플러스 앞](https://map.naver.com/p?p=q-Vci1u5zH7OVklbCQSp-Q,114,-10,80,Float), [광장 횡단부](https://map.naver.com/p?p=cZltSHzXkOdUBuoup6idrg,115,-10,80,Float), [수성프라자 옆](https://map.naver.com/p?p=XKvOg6du1qHfvik9fic77A,115,-8,80,Float), [약국 모서리](https://map.naver.com/p?p=mFuDuTNNRYvFEHnRHEcCrQ,-64,-10,80,Float)까지 진행 방향과 역방향을 대조했다.

- 동쪽으로 가는 일방통행 도로 양쪽에 노상 주차면과 회색 보도가 있다. 두 끝 횡단보도와 광장 앞 두 줄 횡단보도, 황색 점자블록, 흰 마름모와 화살표, 여성안심 표시를 반영했다. [광장 쪽](https://map.naver.com/p?p=R1lwcVseFzGxe15B7fjcdQ,-114,-7,55,Float)과 [맞은편](https://map.naver.com/p?p=cZltSHzXkOdUBuoup6idrg,36,-9,58,Float)의 포장과 차단 말뚝을 구분했다.
- 양끝 교차로는 기존 위치에 두고 중간 차도 폭을 6.6m에서 7.6m로 넓혔다. 연석과 보도, 길 가장자리의 차량 위치가 함께 변한다. 원본의 긴 직선 구간에서 보도가 좁아지는 쪽에 따라 도로 중심을 남쪽으로 최대 1.58m, 북쪽으로 최대 2.04m 옮겼다. 이 값과 주차 구획 수는 모형의 추정치다.
- [길가 주차기](https://map.naver.com/p?p=R1lwcVseFzGxe15B7fjcdQ,-32,-8,72,Float)와 보호대를 주차면 경계에 만들었다. 지하 진입부, 보행 통로와 횡단보도 앞에는 주차면을 비웠다. 길가 기기는 외형과 충돌만 구현했다. 차량이 실제로 입차 후 정산하고 나가는 장소는 남광장 지하다.
- 원본의 두 보도와 세 횡단부, 광장 안쪽 보행 동선, 중앙 통행 차로를 검사한다. 상가 벽과 차고 개구부, 나무와 간판은 별도 조사·검증 대상이다.

## 동탄지성로에서 한빛 주차장 사이까지

2026년 6월 네이버 거리뷰 [동탄지성로에서 북쪽](https://map.naver.com/p?p=EJUKRO5v8KxGo23ebZ56Ww,20,-6,76,Float), [방지턱에서 남쪽](https://map.naver.com/p?p=EsMySDDbLOToDdgi-LHCfQ,169,-10,80,Float), [수성프라자 앞 교차로](https://map.naver.com/p?p=CKtl5fQEgxKURXm4TSVVqQ,16,-8,77,Float), [동쪽 일방통행 출구](https://map.naver.com/p?p=mFuDuTNNRYvFEHnRHEcCrQ,68,-6,80,Float)를 대조했다.

- 양방향 구간의 황색 중앙선, 가장자리 선, 남쪽의 빗금형 방지턱 표시, 진행 방향 화살표를 추가했다. 사거리 세 방향과 남쪽, 북쪽의 횡단부 다섯 곳을 낮췄다. 서쪽 횡단부는 앞 구간에서 이미 연결했다. 방지턱 표시는 차량의 상하 동작에 영향을 주지 않는다.
- [북쪽 두 줄 횡단보도](https://map.naver.com/p?p=1etJML-cGkrxd_CDocLUzA,24,-7,55,Float)와 [주차장 양쪽 갈림길](https://map.naver.com/p?p=yOyVmffr_akrTAvVNXx6zQ,25,-9,80,Float)을 구분했다. 보도 안쪽 사유지까지 거리가 일정하지 않아 포장 재질과 폭을 구분했다. 남쪽 모서리 한 곳에서 점자블록과 통행선이 기존 가로수를 돌아간다.
- 월드프라자 정철황소곱창 옆 [호텔 제이 간판 아래](https://map.naver.com/p?p=EsMySDDbLOToDdgi-LHCfQ,-31,-6,72,Float)를 [반대쪽](https://map.naver.com/p?p=98cvLxreqgRDow2K4ICVVQ,-101,-6,70,Float)에서도 확인했다. 보도를 건너는 차량 포장, 낮은 연석, 황색 점선, 배수로를 추가했다. 원본 양쪽 건물 끝의 틈을 기준으로 맞춘 추정이다. 실제 차고 소유 경계와 지하 구조는 확인하지 못했다. 건물 개구부와 짝을 맞춘 차량 진입부 수에는 더하지 않았다.
- 입구 안쪽의 기둥과 벽을 따라 직진하는 폭 2.08m의 차체에 대해 최소 여유를 기록한다. 개발 중 임시로 둔 좌우 각 13.2cm의 여유를 이 틈에서는 확보할 수 없었다. 좌우 최소 10cm 미만은 검사 실패로 두고 13.2cm 미만의 근접 표본도 함께 출력한다. 이 수치는 게임 모형에서 나온 값이다.

## 한빛제2 노외 주차장과 호텔 앞 노상 주차면

[한빛제2 주차장 정보](https://life.ttpk.co.kr/parking/12017)에서 반송동 89의 노외 주차장 60면과 장애인 전용구역 유무를 확인했다. [한빛 노상](https://life.ttpk.co.kr/parking/2182)과 [한빛 지하](https://life.ttpk.co.kr/parking/10393)는 별도 시설이다. 길가의 32면은 이번에 조사한 한 구간 안에서 모형으로 배치한 수량이다. 노상 전체의 공식 면수를 뜻하지 않는다.

- 2026년 6월 네이버 거리뷰 [남쪽에서 본 일방통행](https://map.naver.com/p?p=Wb9K2-tQMhyQyDkd6G9N0g,12,-8,75,Float), [도로에서 본 주차 열](https://map.naver.com/p?p=KlyhcqrHfvY_MWJfDfRL6g,-54,-9,82,Float), [북단에서 본 주차 열](https://map.naver.com/p?p=Ixcj6dvZYS4krahL--ZOtQ,-127,-9,80,Float)을 대조했다. 주차장 내부 두 줄과 도로를 향한 외곽 한 줄, 일방통행 및 노상주차장 표시, 둥글게 돌아오는 흰 선을 구분했다.
- [서쪽의 초록 이중 지붕](https://map.naver.com/p?p=MhR1sCUQEigwER1XkPP41Q,143,-8,80,Float)과 [화단 사이 보행로](https://map.naver.com/p?p=PAV13GqjeSVVFuthCbtKCg,128,-9,80,Float), [동쪽 보행부](https://map.naver.com/p?p=W52nudysuZJ0OiynOAl4Ig,-63,-8,79,Float), [상가 사이 통로](https://map.naver.com/p?p=W52nudysuZJ0OiynOAl4Ig,117,-9,78,Float)를 따라 차량 통로와 보행 통로를 분리했다. 이 주차장은 정적 배치이며 정산소의 차단기는 내려져 있다. 실제 동시 주차와 정산 동작은 남광장 지하 시설에서 검증한다.
- [삼성프라자 쪽](https://map.naver.com/p?p=Wb9K2-tQMhyQyDkd6G9N0g,93,-8,79,Float), [스토리호텔 쪽](https://map.naver.com/p?p=KlyhcqrHfvY_MWJfDfRL6g,105,-6,80,Float), [두 입구를 함께 본 모습](https://map.naver.com/p?p=KlyhcqrHfvY_MWJfDfRL6g,119,-11,79,Float), [데이즈호텔 쪽](https://map.naver.com/p?p=zFaz2tZ65h3i5NKFsYIGiw,91,-8,80,Float)에 맞춰 도로 경계와 건물 앞 포장을 구분했다. 원본 건물 간격과 영상에서 보이는 거리가 달라 출입구 중심, 점선 범위와 각 면의 치수는 추정이다. [라마다 주차장 쪽](https://map.naver.com/p?p=shcDQKkePLUKA8WzFmD2LA,102,-10,72,Float)에는 황색과 검은색으로 나뉜 경계가 있다. 이 네 곳은 바깥 보도와 연석을 우선 반영했다. 입면 개방과 차량용 승강기·회전판 작동은 포함하지 않았다.

## 한빛 지하주차장 외부와 상가 사이 보행로

[한빛 지하주차장](https://life.ttpk.co.kr/parking/10393)은 길 건너 한빛제2 노외와 구분한다. 2026년 6월 네이버 거리뷰를 서로 다른 방향에서 대조했다.

- [진입부 정면](https://map.naver.com/p?p=MhR1sCUQEigwER1XkPP41Q,-63,-7,62,Float)과 [차단기 앞](https://map.naver.com/p?p=MhR1sCUQEigwER1XkPP41Q,-70,-2,36,Float)에서 중앙의 검정 안내판, 정산기, 탄력봉 세 개, 황색과 검정의 경계, 양쪽 차단기 위치 차이를 확인했다. 황색 차단기 안내판의 ‘신용카드 결제전용 주차장’도 반영했다. 금속 아치 안에 작은 녹색 지붕이 두 갈래로 나뉜다.
- [수성프라자 방향 모서리](https://map.naver.com/p?p=yOyVmffr_akrTAvVNXx6zQ,-21,-6,52,Float), [건너편 모서리](https://map.naver.com/p?p=1etJML-cGkrxd_CDocLUzA,-93,-8,63,Float)와 [북쪽 상가 보도](https://map.naver.com/p?p=PAV13GqjeSVVFuthCbtKCg,-88,-6,72,Float)에서 보도 경계와 난간이 이어지는 방향을 비교했다. 차도 끝에 남던 원형 연석을 열고 건물 쪽 기존 지붕까지 왕복 차로를 연장했다. 양쪽 보행로에 회색과 적갈색이 섞인 포장을 잇고 북쪽에 낮은 차량 진입 방지대를 두었다.
- 원본 건물 외곽과 골목 중심선을 기준으로 했다. 원본의 낮은 해상도 지형에서 북쪽 지붕이 보도 가까이 내려와 주차장 바닥의 경사를 완화했다. 연결부의 41개 위치에서 지면부터 지붕 곡면까지 모형의 거리를 검사한다. 아치 높이, 난간 간격, 차단기 위치와 포장 모듈 크기는 사진 비례로 추정했다. 이 시설의 차단기는 닫힌 상태로 고정한다. 아래층 경사로와 요금 정산은 이곳에서 재현하지 않았다. 동시 차량 동작은 남광장 지하에서 따로 검사한다.

## 동탄지성로 2 동탄플래티넘 주거동

[KB 단지 정보](https://kbland.kr/se/c/16068)와 거리뷰에서 보이는 쌍용플래티넘 표기를 대조했다. 원본 지도에서 이 건물은 주거동으로 분류된다. 동쪽 호텔 구획과 구분했다. 아래는 주거동을 받치는 구조체와 보행·차량 접근부다. 내부 상업시설 점포별 간판 배치와 호수 조사는 별도다.

- 2026년 6월 네이버 거리뷰 [북쪽 꺾이는 지점](https://map.naver.com/p?p=Jdjou_CROoa_X1Lm-n6eRA,164,6,82,Float), [주차장 정면](https://map.naver.com/p?p=LJZ3llQkxD1oqh5uNyQlDw,-156,-5,59,Float), [길 건너](https://map.naver.com/p?p=Wb9K2-tQMhyQyDkd6G9N0g,-132,15,79,Float)에서 검은 기둥 사이 차량 출입구와 안쪽 중앙 분리대, 양쪽 차단기, 입구의 요금 안내판과 탄력봉, 굽은 노란 경계를 확인했다. 북쪽의 자동 배치 보행 출입문을 걷어냈다. 안쪽은 주거 건물 경계에서 이동이 멈춘다.
- [서쪽 보행 입구](https://map.naver.com/p?p=98cvLxreqgRDow2K4ICVVQ,113,-7,80,Float)에는 계단, 손잡이를 갖춘 옆 경사로와 유리문이 보인다. [8월 남쪽 보행 입구](https://map.naver.com/p?p=SWNRHnZtBYDD-mFdZAXFyQ,18,19,78,Float)는 어두운 벽 안쪽으로 들어간다. 두 입구 위에 PLATINUM 글자가 있다. 보행 통로와 자동차 진입로를 분리했다.
- [남서쪽](https://map.naver.com/p?p=EJUKRO5v8KxGo23ebZ56Ww,57,23,80,Float)에는 모서리를 자른 벽, [남동쪽](https://map.naver.com/p?p=nUAau-YPEuNY5LlXzYBL8A,-41,21,75,Float)과 [동쪽](https://map.naver.com/p?p=DKJVnkN3axiBLgjLvYYNGA,-87,20,80,Float)에는 둥근 벽과 띠창이 있다. 타워와 도로 사이 빈 땅에 하부 구조와 포장, 보행 통로, 난간을 배치했다. 현장 사진과 원본 지도에서 보이는 도로 폭을 기준으로 경사로 길이, 개구 폭, 모서리 반경을 추정했다. 실측도와 지하 내부는 확인하지 못했다.

## 동탄중심상가2길의 아홉 진입부

네이버 거리뷰의 2026년 6월 촬영분과 카카오맵 로드뷰의 2026년 9월 촬영분을 대조했다. 건물번호는 원본의 외곽선과 매장을 연결하는 데 썼다. 도로 쪽 입구가 어느 건물의 정면에 있는지와 지하 주차장 내부가 어느 건물 소유인지는 구분했다. 면별 호수나 내부 차로, 지하 연결은 이번 외부 조사로 확정할 수 없다.

| 보도에서 바라본 위치 | 관찰한 차이와 적용 범위 |
|---|---|
| 아이프라자·리더스프라자 | [네이버 남서쪽](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-28,-7,74,Float)과 [카카오 정면](https://map.kakao.com/?panoid=1214773826&pan=27&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 서로 다른 차로가 나란히 보인다. 동쪽은 [횟집 옆](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,25,-8,44,Float)이고 서쪽은 [주차 안내판 아래](https://map.kakao.com/?panoid=1214773823&pan=27&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)다. 서쪽에 겹치던 주차 구획과 정산기를 조정하고 두 개의 낮은 연석을 나눴다. |
| 리더스프라자·씨티플러스 사이 | [네이버 측면](https://map.naver.com/p?p=q-Vci1u5zH7OVklbCQSp-Q,-20,-8,70,Float)에서 나무 뒤로 좁은 틈이 있으며 [카카오 정면](https://map.kakao.com/?panoid=1214773836&pan=27&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서는 안쪽 차단기와 반사경, 검정·황색 경계가 보인다. 원본 두 건물 사이 틈에 주차 설비를 넣었다. |
| 삼성파크뷰·수성프라자 | [네이버 정면](https://map.naver.com/p?p=XKvOg6du1qHfvik9fic77A,28,-10,48,Float)에서 수성프라자, 제한높이 2.3m 표기와 입출구, 한 쌍의 배수구를 읽었다. [서쪽에서 본 경사로](https://map.naver.com/p?p=qi4v6u3xTTeiMlz9WrgLLQ,73,-8,68,Float)와 [카카오 정면](https://map.kakao.com/?panoid=1214773851&pan=27&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 왼쪽에 별도 내리막이 보여 양쪽 진입부의 바깥 포장과 연석을 분리했다. 왼쪽 경사로의 소유 주체는 미확인이다. |
| 아인슈타인타워·로하스애비뉴 | [네이버 서쪽](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,-116,-8,70,Float)에서 점포 끝을 찾고 [카카오 남향](https://map.kakao.com/?panoid=1214773829&pan=207&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 좌측 지하주차장 글자와 우측 차단기, 두 주차장 앞 노란 점선을 확인했다. 기존 노상 주차 열 끝을 당겼다. |
| 씨엘호텔 부근·편의점 쪽 | [네이버 P 표기](https://map.naver.com/p?p=qi4v6u3xTTeiMlz9WrgLLQ,167,-8,63,Float), [옆 개구부](https://map.naver.com/p?p=SihS3m01TIJ0xXZvAf878A,-128,-8,58,Float)와 [카카오 남향](https://map.kakao.com/?panoid=1214773854&pan=207&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 입구 둘과 작은 경계 단차, 포장 색의 차이를 확인했다. 촬영 월에 따라 간판이 바뀌어 주차장 명칭은 단정하지 않았다. |

출입부 위치와 폭은 보도와 건물 외곽을 기준으로 추정했다. 차도에서 연석을 넘어 건물 앞으로 올라가는 구간을 검사한다. 아홉 곳 중 원래 건물 사이의 통로에는 고정 차단기를 배치했다. 건물 외벽과 맞닿는 여덟 곳은 외부 접근로까지 적용했다. 기존 양쪽 담당이 모두 확인한 29개 개구부 수에 더하지 않았다.

### B의 건물 입면 대조에 쓸 값

[보도 쪽 설계값](../../src/mobility/courts.cpp)이다. 원본 좌표는 포함하지 않았다. 끝점 번호는 원본 건물 꼭짓점 배열의 0 기준 색인이다. 중심 비율은 바로 전 꼭짓점에서 해당 끝점까지의 거리에 대한 비율이다. 너비는 보도와 맞닿는 모형의 폭이며 측량값이 아니다. 실제 출입문, 기둥이나 가로수와 겹치면 양쪽 중심과 너비를 함께 조정한다.

| 원본 ID | 끝점 | 중심 비율 | 너비(m) | 거리 방향 |
|---:|---:|---:|---:|---|
| 116 | 4 | 0.845 | 5.48 | 남쪽 |
| 108 | 3 | 0.127 | 4.36 | 남쪽 |
| 94 | 3 | 0.866 | 4.13 | 남쪽 |
| 92 | 4 | 0.205 | 6.59 | 남쪽 |
| 80 | 5 | 0.150 | 5.02 | 북쪽 |
| 78 | 2 | 0.873 | 3.85 | 북쪽 |
| 93 | 1 | 0.139 | 4.72 | 북쪽 |
| 85 | 1 | 0.867 | 4.29 | 북쪽 |

씨티플러스와 리더스프라자 사이에서는 108번의 3번 꼭짓점과 103번의 2번 꼭짓점 사이로 진입한다. 별도의 벽 관통은 필요 없다. 내부가 보이는 위치에 가짜 매장 문이나 유리벽이 있으면 두 측벽의 점포 배치를 대조한다.

## 동탄지성로 소방서부터 월드프라자까지

네이버 지도에서 2026년 8월 거리뷰를 확인하고, 다른 각도와 노면 글씨가 필요한 곳은 2026년 9월 카카오맵 로드뷰로 대조했다. 서쪽 사거리의 [정지선](https://map.naver.com/p?p=ms65VR0tk0-oBvBhPbk4aw,-64,-7,80,Float), [소방서 앞 세 차로](https://map.naver.com/p?p=2GcXHd1UgA55n9g8581UAw,-65,-7,80,Float), [좌회전 포켓과 분리 난간](https://map.naver.com/p?p=-H_s2ocSeCIZXS9FzSCMCQ,110,-7,80,Float), [월드프라자 앞 두 차로와 중앙부 설비](https://map.naver.com/p?p=fcuTQO4dJFSG4fg_0BbYjg,-64,-7,80,Float), [플래티넘 쪽 사선 표시](https://map.naver.com/p?p=8EU5VlF_z1BOIIeEHMIDSA,112,-7,80,Float)를 기준으로 차선을 나눴다. 소방 차량 출동 공간 앞에는 중앙 난간을 두지 않았다.

원본 도로의 중심선에서 건물 쪽으로 잰 연석 거리는 구간별로 5m에서 최대 8.76m까지 늘어난다. 차로 수와 포장 변화에 맞춘 추정값이다. 반대편 기존 버스 정류장과 두 횡단보도의 끝점은 유지했다. [차량 접근과 보도 검사](../../qa/mobility/jiseong.hpp)는 차도와 보도가 만나는 부분의 단차와 포장 경계, 보행과 차선 안의 고정물 충돌을 다룬다.

| 위치 | 관찰 내용과 적용 범위 |
|---|---|
| [반송119안전센터 앞](https://map.naver.com/p?p=KolgblTNjAJcJgEOtcS5Zw,28,-7,80,Float) | [동쪽 사선](https://map.naver.com/p?p=Sm3JKD91TWwDqW41TUKgmg,2,-7,80,Float)에서 이어지는 노란 글자를 대조했다. [카카오맵 정면](https://map.kakao.com/?panoid=1215011006&pan=22&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에 보이는 소방차출동로와 주정차금지 표기, 흰 점선, 긴 배수로, 차고 앞 유도선 세 쌍을 배치했다. 출동 차량의 거동이나 차고 안쪽은 범위에 포함하지 않았다. |
| [동탄지성로 20](https://map.naver.com/p?p=2GcXHd1UgA55n9g8581UAw,28,-7,80,Float) | 베스트아이들병원 간판 아래 P 표지와 차단기가 보이고 [9월 정면](https://map.kakao.com/?panoid=1215010992&pan=22&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에는 흰 승용차가 나오는 장면이 있다. 이전에 적은 타이어 작업장 분류를 정정했다. 소방서 출동로와 분리해 보도블록 포장, 꺾이는 점자블록, 가장자리 빗물받이를 배치했다. |
| [동탄지성로 18](https://map.naver.com/p?p=-H_s2ocSeCIZXS9FzSCMCQ,22,-7,80,Float) | [왼쪽의 주차장 입구 글자](https://map.kakao.com/?panoid=1215010985&pan=22&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)와 오른쪽 붉은 경계 표시를 기준으로 포장과 연석을 조절했다. |
| [금정프라자와 삼현빌딩 사이](https://map.naver.com/p?p=79mjNnumZWNMTZ1O_9JWQQ,20,-7,80,Float) | [정관장 옆](https://map.kakao.com/?panoid=1215010971&pan=22&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 검은 난간이 끊긴다. 낮은 연석과 건물 사이 보행 통로를 이어 놓았다. 차량 폭의 여유만 검사했다. 지하주차장인지 확인할 수 없었다. |
| [삼현빌딩 동쪽 끝](https://map.naver.com/p?p=q7LMDk7jCnafWXlFOpTxHg,23,-7,80,Float) | 이디야 서쪽으로 보도를 건너는 곳은 양쪽 배수구 사이의 단차를 줄였다. 8월 거리뷰에서 어두운 입구 오른쪽 기둥에 14번 주소판이 붙어 있다. [9월 카카오 정면](https://map.kakao.com/?panoid=1215010948&pan=22&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에도 같은 검은 외벽에 골프존파크 주차장 입구와 위드아동발달상담센터 표기가 보인다. [화성시 시설 안내](https://gowith.hscity.go.kr/facilities/facil.jsp?iname=%EB%8F%99%ED%83%84%EC%9C%84%EB%93%9C%EC%95%84%EB%8F%99%EB%B0%9C%EB%8B%AC%EC%83%81%EB%8B%B4%EC%84%BC%ED%84%B0&seq=127&snum=1)는 이 센터를 동탄지성로 14 삼현빌딩 403·404호에 둔다. 따라서 입구 정면은 삼현빌딩 쪽으로 분류한다. 지하 연결과 주차장 공동 사용 여부는 미확인이다. 현재 보도만 연결돼 있고 벽면까지 맞춘 50곳에 넣지 않았다. |

이번 다섯 곳은 외부 접근부다. 케이엠타워와 금정프라자는 건물 외벽이 열릴 때 [중심과 폭](../../src/mobility/jiseong.hpp)을 다시 대조한다. 입구가 확인된 통합 진입부 29곳에 중복해 더하지 않았다.

## 노작로 북쪽 상가 앞 자전거길과 보행 구분

2026년 8월 네이버 거리뷰의 상가 쪽과 차로 쪽 사진을 비교했다. 버스와 화물차에 가린 곳은 2026년 9월 카카오맵 로드뷰와 인접 촬영 지점으로 보완했다. 거리뷰에는 건물 사이 보행 통로, 서비스용 후면 출입로, 도로변 정류장이 서로 다른 높이와 깊이로 나타난다. 건물 앞을 모두 차로로 연결하면 큰길 보도가 끊긴다.

| 구간 | 보도와 차도에서 관찰한 특징 |
|---|---|
| [플래티넘 동쪽](https://map.naver.com/p?p=DKJVnkN3axiBLgjLvYYNGA,-61,-7,80,Float) | [카카오 9월](https://map.kakao.com/?panoid=1214615810&pan=299&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에도 검은 기둥에 은색 곡선 세 줄이 보인다. 횡단보도 앞은 열어 놓고 분홍색 모서리에서 상가 쪽으로 보도 폭을 바꿨다. |
| [노작로 193 삼성프라자](https://map.naver.com/p?p=rvYdzqBPDPiKITWSaUKbMw,-68,-7,80,Float) | [옆면](https://map.naver.com/p?p=WADRKyORPLs1ItMWrOXi6g,-51,-7,80,Float)에서 흰 자전거 그림과 바랜 붉은 포장을 읽었다. 연석과 자전거길 사이에는 가로수 보호틀이 들어갈 띠가 있다. 차량 접근부는 서쪽 골목과 따로 확인한다. |
| [노작로 195](https://map.naver.com/p?p=-fjsKNaiEDqiFnP-4dc8iw,-64,-7,80,Float) | [카카오 로드뷰](https://map.kakao.com/?panoid=1214615798&pan=296&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 뒤로 물러난 점포 앞 바닥과 나무 사이 간격을 대조했다. 보도와 자전거길을 나란히 이어 주었다. |
| [노작로 197 데이즈호텔](https://map.naver.com/p?p=pi7GUU95Xz1FGMx4T2ffHg,-61,-7,80,Float) | [카카오 북쪽](https://map.kakao.com/?panoid=1214615793&pan=301&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 녹색 거치대, [네이버 북쪽](https://map.naver.com/p?p=nQK26HG3obsf4YcH50fmdw,-59,-7,80,Float)에서 대여 자전거와 건물 옆 통로를 확인했다. 자전거를 통행 띠 바깥에 세웠다. |
| [노작로 199](https://map.naver.com/p?p=90UhhSx9wDrrJxF24yBBCQ,-59,-7,80,Float) | [커피 매장 앞](https://map.naver.com/p?p=79ZqskYs_0PuhL8HOv6zxA,-55,-7,80,Float), [라마다 표지 옆](https://map.naver.com/p?p=HqynWoRQ3PkNbJKnMlshfw,-62,-7,80,Float), [검은 기둥이 다시 시작되는 곳](https://map.naver.com/p?p=wjg5o5Zu1WJHSTZL3ln2Rg,-60,-7,80,Float)을 구분했다. 현재 정류장 구조의 뒤쪽으로 자전거길을 굽혔다. 쉘터 중심과 가로수 자체의 재배치는 B 대조가 남았다. |

[유턴과 직진 표시](https://map.naver.com/p?p=L6oDz6iG-ASHvFpGRk86Hw,115,-7,80,Float), [횡단 예고 마름모](https://map.naver.com/p?p=L6oDz6iG-ASHvFpGRk86Hw,206,-7,80,Float), [중앙 녹지](https://map.naver.com/p?p=nQK26HG3obsf4YcH50fmdw,117,-7,80,Float), [정류장 쪽 주황색 유도봉](https://map.naver.com/p?p=90UhhSx9wDrrJxF24yBBCQ,119,-7,80,Float)도 대조했다. 길이·폭과 주차 자전거 수는 장면 재현을 위한 추정치다. 거치된 자전거는 고정 차량이다. [검사](../../qa/mobility/nojak.hpp)는 걷는 사람과 자전거 폭의 연속 통행, 정류장과 횡단보도로 가는 경로, 큰길 세 차로를 대상으로 한다.

## 메타폴리스 C·D동 서측 진입로와 동탄중앙로 보도

2026년 6월 네이버 거리뷰와 9월 카카오 로드뷰에서 동탄중앙로 측도에 면한 진입부를 비교했다. [서측 정면](https://map.naver.com/p?p=tVHdTXSiYu7S0it15aC9xw,80,-7,80,Float)에 횡단 표시 뒤쪽으로 중앙 화단과 덮개가 보인다. [북쪽에서 본 방향 표지](https://map.naver.com/p?p=JQ-jwDltngujoLdJvgXqaw,-6,-7,80,Float)와 [단지명](https://map.naver.com/p?p=Nj-uC44o8ATeoRRGVQRFnw,135,-7,80,Float)을 함께 확인했다. 북향 차량에서 보이는 P·C·D 표지의 위치와 읽는 방향을 맞췄다. 남쪽 타임테라스 B 매장 앞이나 지하층 내부 진출입구로 분류하지 않는다.

| 확인한 구간 | 반영 범위 |
|---|---|
| [횡단보도 남향](https://map.naver.com/p?p=HxO-cLtfZfckCyqa5uDm1A,184,-7,80,Float)과 [차량 진입 방향](https://map.kakao.com/?panoid=1215010505&pan=88&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 횡단보도는 동탄중앙로와 나란히 진입로를 가로지른다. 바깥 연석을 굽히고 보행 방향으로 낮췄다. 점선과 흰색 실선 뒤에 석재 포장과 배수로를 넣었다. |
| [북측 경계](https://map.naver.com/p?p=HxO-cLtfZfckCyqa5uDm1A,94,-7,80,Float)와 [남측 경계](https://map.kakao.com/?panoid=1215010490&pan=70&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 차도 측 검은 난간, 회색 띠가 섞인 보행 포장, 노란 유도선, 단지 쪽 붉은 자전거길 순서다. 보도 위에 차량 진입 포장을 연장하지 않았다. |
| [기둥 위치와 굽은 덮개](https://map.kakao.com/?panoid=1215010512&pan=103&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 중앙 화단 양쪽의 기둥이 각각 두 개의 통과 공간을 나눈다. 기둥 밑에 노란 보호대를 넣고 양쪽으로 통과할 공간을 남겼다. |

기존 도로 1399와 회차로 1195, 보행로 1270을 기준으로 맞췄다. 폭, 높이, 기둥 간격과 후열 깊이는 사진 속 차량과 횡단선, 기존 도로를 참조한 추정치다. 내부 회차로까지의 연결은 원본 지도의 형상을 따른다. 차단기, 지하층 연결, 주차 요금과 영업 시설은 이 자료로 확정하지 않았다.

## 메타폴리스로 타임테라스 B 지하주차장 입구

동탄중앙로 측도에 있는 C·D동의 입구와 다른 곳이다. 네이버 거리뷰를 남쪽에서 북향으로 확대해 **타임테라스 주차장 B**, **진입금지 OUT**, **B BLOCK 입구**, **IN ↓**를 읽었다. 출차 표시가 왼쪽이고 주차장으로 들어가는 차로가 오른쪽이다. 흰색 주차장 표지를 가운데 두고 왼쪽에 방향이 갈리는 노면 화살표 두 개가 보인다. 안쪽 흰 패널의 홈플러스 상호는 사진의 표기로만 사용했다. 현재 영업 여부를 나타내지 않는다.

| 2025년 10월 네이버 거리뷰 | 대조와 구현 범위 |
|---|---|
| [주차장 표지와 차로별 글자](https://map.naver.com/p?p=ChwoMW8F1IfkU_zmf_lpSA,4,-5,20,Float) | 표지판, 기둥 뒤의 노란 시설물, 출차선 분리선과 두 회전 화살표를 구분했다. 주차장 전용 글자는 A의 벡터 글자를 사용한다. |
| [횡단보도 서쪽](https://map.naver.com/p?p=5O2jUupiaXghMUQQwTDHzA,24,-5,27,Float)과 [동쪽](https://map.naver.com/p?p=j9qiQS8x9ScNE7f8YrBmeg,-26,-7,61,Float) | 도로와 평행한 횡단보도, 뒤쪽 사선 포장, 입구 양옆 경계석을 확인했다. 보행선과 자전거길이 입구를 지나도록 연석을 낮추고 차로를 넓혔다. [교차로에서 동향](https://map.naver.com/p?p=5O2jUupiaXghMUQQwTDHzA,94,-7,80,Float)으로 재확인해 방향 전환 구간의 중앙 난간과 황색선을 끊었다. |
| [매장 정면](https://map.naver.com/p?p=bBbqb4nsk9kWi3atkqjNrQ,7,-7,80,Float)과 [서쪽 자전거길](https://map.naver.com/p?p=pNBI-xakuB6upXEHpX8VzQ,7,-7,80,Float) | 인도 안쪽의 붉은 포장을 유지했다. [2026년 9월 카카오 동측](https://map.kakao.com/?panoid=1214774507&pan=19&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)과 [서측](https://map.kakao.com/?panoid=1215010422&pan=22&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서도 나무와 경계석을 확인했다. 입구 표지는 카카오에서 버스에 가리는 곳이 있어 네이버 정면을 우선했다. |

기존 도로 1105의 남단과 보행로 1270을 기준으로 삼았다. 높이와 폭, 경사, 지하 진입부의 길이는 실측치가 아니다. 거리뷰에서 확인되지 않은 주차장 내부의 층별 동선과 주차면, 요금 체계는 만들지 않았다. 지하에서는 확인 가능한 진입 구간 끝에 이동 경계가 있다. 남광장 다중 차량 시뮬레이션과 별개다.

원본 모드에서 진입부의 공용 가로등과 나무는 같은 줄의 바깥쪽으로 옮겨야 한다. A의 `mallramp::Mouth::setback`은 서측 출구와 동측 입구에 맞춰 이격 위치를 정한다. 통합 브랜치에 이 함수를 호출하는 변경을 따로 분리했다. 양쪽 작업을 합칠 때 같은 위치에 공용 시설물을 다시 배치하지 않는다.

## 동탄지성로 타임테라스 A 지하주차장 입구

북측 진입로 1123과 보행로 1385가 만나는 지점을 확인했다. 메타폴리스 아파트 A·B동의 서쪽 입구와 구분한다. 남쪽 타임테라스 B와 글자의 형태는 비슷하지만 위쪽 덮개와 출입 방향이 다르다.

| 관찰 지점 | 현장에서 보이는 단서와 적용 범위 |
|---|---|
| 네이버 2024년 4월 [입구를 바로 본 사진](https://map.naver.com/p?p=mhr9IctTqQIUTTUc9FZazw,187,-3,23,Float)과 [분리대 쪽](https://map.naver.com/p?p=mhr9IctTqQIUTTUc9FZazw,166,-7,61,Float) | **타임테라스 주차장 A** 독립 표지, 오른쪽 **A BLOCK 입구 IN ↓**, 왼쪽 **진입금지 OUT**. 노란 덮개 두 개, 각진 기둥과 뒤쪽 둥근 기둥 두 개, 입차 쪽에 더 길게 나온 건물 하부와 표지 위 창을 구분했다. |
| [서쪽 모서리](https://map.naver.com/p?p=mhr9IctTqQIUTTUc9FZazw,239,-7,80,Float)와 [2026년 6월 북측](https://map.naver.com/p?p=UE9DMuIc0Lg6d-y89-Dalg,194,-7,80,Float) | 나무와 관목 아래 바위, 보도 포장과 노란 점자블록, 차도 쪽 흰 횡단 표시를 확인했다. 경계석을 양옆에서 낮추고 안쪽 배수구와 포장 경계를 그렸다. 공사 가림막은 위치가 달라 영구 벽으로 옮기지 않았다. |
| 카카오 2026년 9월 [동탄지성로에서 남향](https://map.kakao.com/?panoid=1215015499&pan=204&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)과 [동쪽 모서리](https://map.kakao.com/?panoid=1215015509&pan=240&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 출구와 입구가 표지를 사이에 두고 나란히 있는지 다시 확인했다. [서측 별도 입구](https://map.naver.com/p?p=qhUhSyFG95XxJX-3t-E-mQ,66,-7,80,Float)는 [다른 시기의 사진](https://map.kakao.com/?panoid=1215010664&pan=79&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)과 비교했다. 서측 진입부는 보행 경계 밖이며 여기서 구현한 진입부에 포함하지 않는다. |

[교차로에서 동쪽](https://map.naver.com/p?p=mhr9IctTqQIUTTUc9FZazw,92,-12,80,Float), [서쪽 모서리](https://map.naver.com/p?p=mhr9IctTqQIUTTUc9FZazw,-84,-9,80,Float), [맞은편 도로](https://map.naver.com/p?p=mhr9IctTqQIUTTUc9FZazw,19,-7,80,Float)에서 흰색 곡선 유도선, 황색 빗금과 짧은 말뚝을 확인했다. 중앙선을 교차로 앞에서 끊고 모서리를 넓혔다. [동쪽에서 본 포장](https://map.naver.com/p?p=UE9DMuIc0Lg6d-y89-Dalg,-74,-11,80,Float)에는 초록 유도선과 붉은 띠가 남아 있다. 가림막과 공사용 철판을 제외하고 색띠가 이어지는 부분만 근사했다.

기존 건물 옆의 좁은 막다른 길을 보행로와 직각으로 만나는 입구로 넓혔다. 차로 폭과 깊이, 경사, 기둥 사이 거리, 보도 폭과 경계석 높이는 시야와 기존 지형을 고려해 조정한 모델 치수다. 차량의 실제 회전 규칙, 지하층 내부, 정산 방식은 확인되지 않았다. 모델에서 확인 가능한 내리막 끝에 이동 경계를 뒀다.

첫 통합 검사에서는 기존 상가 측문의 접근 여유가 부족해 엔진이 문 하나를 유리창으로 바꿨다. 경사로 축을 동쪽으로 2.90m 더 옮기고 화단 길이를 줄였다. 서쪽 보도에서 화단을 돌아 두 측문까지 이어지는 보행선과 문 앞의 통행 폭을 확인했다. 생성된 문 자체가 누락되는 문제를 찾기 위해 측벽 문 개수 검사도 추가했다.

## 미래마켓24 동쪽 보도와 동탄중심상가1길의 노상 주차

[동탄중심상가1길 28 동면](https://map.naver.com/p?p=xiD6JKfd9EArMg1t0FWNDg,-46,-7,80,Float)에서 붉은 벽 끝을 넘어 북쪽으로 보자 보도가 노상 주차 차량 앞에서 이어졌다. 도로 1069와 경계선 1597 사이에서 지상 주차장의 외곽을 전부 출입구로 그렸던 구간을 좁혔다. 이곳은 남광장 지하주차장과 분리된 기존 2번 주차장이다.

| 거리뷰 | 확인한 내용 |
|---|---|
| 네이버 2026년 6월 [입차 쪽](https://map.naver.com/p?p=bNLGR7XCYQBUE7trkmW0qA,-87,-7,80,Float)과 [출차 쪽](https://map.naver.com/p?p=xHvRnqVvX9H5bNodOPrDdw,-54,-7,80,Float) | 회색 사각 블록과 노란 유도선이 주차된 차들 바깥으로 이어진다. 모퉁이에서 보행로를 따라 꺾이며 차가 다니는 낮은 부분에서 끊긴다. 가로수 보호판 안쪽에 통과 폭을 남겼다. |
| [네이버에서 본 건너편 모서리](https://map.naver.com/p?p=2lQWvZPqtLiC9UPSocjlQA,-135,-7,80,Float)와 카카오 [주차장 동쪽](https://map.kakao.com/?panoid=1214774749&pan=273&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW), [교차로 쪽](https://map.kakao.com/?panoid=1214774746&pan=225&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 검은색 짧은 말뚝, 옅은 분홍색 가장자리와 굽은 황색 점자 유도선을 확인했다. 보도와 차도 사이의 큰 독립 P 표지가 보이지 않아 모형에서 보행선을 막던 표지를 뺐다. |
| [남쪽을 서쪽에서](https://map.naver.com/p?p=U6SgEOjJCu1pnTiD7FKL6g,24,-7,80,Float), [동쪽에서](https://map.naver.com/p?p=8tpbizVFHHu4H7wkV4lMZQ,42,-8,80,Float), [카카오 보조 관찰](https://map.kakao.com/?panoid=1214774928&pan=24&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 붉은 창고 벽을 따라 평행 주차 구획과 가로수, 파란 기둥과 검정·노랑 보호대가 있다. 보도 가장자리가 차로를 따라 굽는다. 후면 차량의 수와 배치는 한 시점의 관찰을 이용한 근사다. |

보도는 이동 중인 차량이 지나가는 공간을 제외한 양쪽에서 연결했다. 기존 후진 주차의 두 주차면과 주차장 내부 횡단보도를 유지한다. 보도 폭과 노상 주차 구획 길이는 현장 실측값이 아니다.

## SM프라자와 씨티21 사이의 흰 차양

동탄중심상가1길 11과 15 사이를 재확인했다. 남쪽에서 본 흰 차량 한 대를 근거로 이 구간을 지상 주차로 분류한 이전 기록을 수정한다.

- 네이버 2026년 6월 [정면 확대](https://map.naver.com/p?p=WqKBCH64JmAOqD6FZSYYkQ,1,-6,18,Float)에서 낮은 아치형 차양과 안쪽으로 내려가는 길, 배수구, 양쪽 옹벽을 확인했다. [동쪽에서 본 입구](https://map.naver.com/p?p=QjvBH7gotAPIWy6llyIfZg,-49,-9,14,Float)에 오른쪽의 세로 **출차주의** 표지와 경광등, 검정·노랑 하단 보호대가 보인다. 가려진 안내문의 일부 숫자만으로 요금이나 관리 주체를 특정하지 않았다.
- [네이버 서쪽](https://map.naver.com/p?p=_kKKFOB-I5-IS0bedo-4MA,-9,-7,80,Float), 카카오 [가로수 쪽](https://map.kakao.com/?panoid=1214774857&pan=311&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)과 [동쪽](https://map.kakao.com/?panoid=1214774860&pan=300&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 상가 앞 회색 보도, 점자 유도선, 노상 주차와 파란 기둥, 붉은 블록의 진입부를 비교했다. 동쪽에 따로 있는 반달호텔의 초록색 경사로와 분리했다.

주차장으로 들어가는 길은 두 건물 사이의 통로다. 건물 외벽 자체를 뚫지 않는다. 양측 점포의 도로 쪽 출입문은 유지하고, 통합본에서는 경사로를 향하던 자동 생성 매장들을 측벽으로 바꾼다. 차양의 높이와 길이, 경사 및 도로 쪽 개구 폭은 모형 추정치다. 보이지 않는 내부 주차면과 회차 동선은 만들지 않았고, 후면 보행로 전에 벽으로 막았다.

## 씨티21의 반달호텔 입구

[동탄중심상가1길 15](https://map.naver.com/p?p=QjvBH7gotAPIWy6llyIfZg,-31,-8,52,Float)의 2026년 6월 사진에서 검은 아치 위 HOTEL과 BANDAL 사이에 노란 초승달이 있다. [카카오 정면](https://map.kakao.com/?panoid=1214774860&pan=349&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)과 [측면](https://map.kakao.com/?panoid=1214774857&pan=311&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 두 진입부의 위치와 깊이를 대조했다.

녹색 바닥이 있는 쪽은 도로 면에서 벽까지 물러나 있다. 입구까지 약 4.11m 구간에 약 49cm의 높이 차를 두고 바닥과 충돌 지형에 같은 경사를 적용했다. 이 공간에 옅은 초록색 골조와 덮개, 양쪽 검정·노랑 보호턱, 배수구를 놓았다. 도로에서 보도까지는 붉은 블록을 깔고 둥근 회색 경계를 안쪽 녹색 바닥에 맞췄다. 오른쪽 이동식 안전대는 사진상 관찰한 위치를 참고했다. 서쪽 흰 차양과의 사이에는 보도가 이어진다.

통합본에서는 원본 건물 25번의 5에서 6으로 향하는 면 중앙에 폭 4.2m로 가정한 차고를 연결한다. 양쪽으로 들어간 벽에는 가상의 출입문을 두지 않는다. 보행자와 차량은 진입로를 가로지를 수 있다. 후면 벽에서 이동은 끝나며 내부 주차면 수와 실제 경사각은 확인하지 못했다.

## 메타폴리스로 남쪽 상가 네 곳과 동탄중심상가1길 34

네이버 거리뷰 2026년 8월을 기준으로 북쪽의 차량 출입구를 확인하고 카카오 로드뷰와 대조했다. 도로에서 남쪽으로 보고 있을 때 왼쪽이 동쪽이다. 출입구 중심은 각 건물의 북쪽 벽 동쪽 끝에서 서쪽으로 잰 비율이다. 폭과 차단기 위치는 관찰에 따른 근사치다.

| 건물과 근거 | 위치와 포장 |
|---|---|
| 메타폴리스로 44 거성프라자 [정면](https://map.naver.com/p?p=TzR-BujyKVSQnGcEMn_w3A,172,-9,35,Float) · [담장 옆](https://map.naver.com/p?p=fRjci15jSc_TglGWSzuFPQ,-153,-7,41,Float) | 동쪽 끝 12%, 3.8m. 도로 건너 식재 뒤로 주차 표지와 진입부가 보인다. 가리는 글자는 단정하지 않고 P만 표시했다. |
| 메타폴리스로 42 디앤씨빌딩 [두 입구](https://map.naver.com/p?p=Uf_0kghgCdn-MoPA-xhv6w,-179,-7,40,Float) · [측면](https://map.naver.com/p?p=gmwFRX4jtROZDxSUl7mNKQ,-148,-7,32,Float) | 동쪽에서 89%, 서쪽 끝 부근에 폭 3.8m. 검은 간판 옆에 지하주차장 표기와 사각 판석이 있다. 인접한 38번 출입구와 같은 차선으로 처리하지 않는다. |
| 메타폴리스로 38 천년프라자 [건물 번호와 표지](https://map.naver.com/p?p=fXOIlxUBQm-aFbBvY0m5ig,158,-6,28,Float) · [카카오](https://map.kakao.com/?panoid=1214774421&pan=179&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 동쪽 끝 11%, 3.8m. 회색 블록과 작은 원형 뚜껑 두 개, 붉은 간판 아래 세로형 주차 안내가 있다. |
| 동탄반석로 144 동탄 스카이뷰 빌딩 [주황색 점포](https://map.naver.com/p?p=9tmZ3ynR_ucO5t2Rf7VCig,-168,-6,37,Float) · [교차로](https://map.naver.com/p?p=ovLL_90jI4bc4gfHfNo9HA,-127,-9,47,Float) · [카카오](https://map.kakao.com/?panoid=1214774430&pan=206&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 동쪽 14%, 3.76m. 주황색 셔터 옆에 붉은 포장이 깔려 있다. 꽃집과 카페의 서쪽 모서리는 보도와 말뚝으로 구분한다. |

차도 쪽에서 가로수와 지지대, 가로등이 새 진입로를 막지 않도록 통합본에서 같은 보도를 따라 옮겼다. 벽 안쪽의 차단기는 외관용이다. 실제로 주행할 수 있는 범위는 출입구 앞의 접근부까지다.

동탄중심상가1길 34 남측은 네이버 2026년 6월 [골프 간판](https://map.naver.com/p?p=srhB0me_PBPB6ZfAQPzoWg,13,-10,64,Float)과 [노상 주차](https://map.naver.com/p?p=srhB0me_PBPB6ZfAQPzoWg,65,-9,42,Float), [카카오 보조 시점](https://map.kakao.com/?panoid=1214774950&pan=24&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 보았다. 파란 기둥과 노상 주차줄, 가로수 안쪽을 잇는 인도를 보완했다. 초록색 차양 왼쪽과 오른쪽에 별도의 진입로가 있다는 근거는 찾지 못해 기존 원영빌딩 진입로를 유지했다.

## 스타즈호텔 앞 버스 하차 구역과 지하 램프

동탄반석로 171 정면에서는 동측 벽의 북쪽 끝이 램프이고 중앙부가 호텔 출입문이다. [2024년 4월 램프 앞](https://map.naver.com/p?p=u41f1OPZmViLBMo-MfUt5g,-79,-7,80,Float)의 사선 기둥과 울타리, [2026년 6월 길 건너](https://map.naver.com/p?p=hrDSaG9EYdK6CLBMgUE7mQ,-90,-13,56,Float)의 개구부와 흰색 횡단 표시를 대조했다. 램프 모델은 원본 북동쪽 벽의 남단부터 69%, 폭 6.2m로 설정했다. 아래 간격은 원본 외곽과 사진에서 추정한 모델 값이다.

- [진입 방향](https://map.naver.com/p?p=xf-lka-5zNyZFmiI2K4IuQ,-96,-7,80,Float)에는 램프 바로 앞 고무봉 3개와 분기 화살표가 보인다. 램프 앞 진입로에서 남측 도로 복귀부까지의 간격은 31m로 설정했다. 두 곳 모두 도로 쪽 연석을 낮추고 보행 표시를 연결했다. 지하 램프 수에는 이 하차 전용 복귀부를 포함하지 않는다.
- [호텔 앞 보조 차로](https://map.naver.com/p?p=D7FDBVMcfUTnMWaMbUShnA,10,-8,80,Float)와 [현관 캐노피 앞](https://map.naver.com/p?p=ItTrHnbR9FEYGZHnsuIypQ,-38,-8,80,Float)의 하차 구역을 대조했다. 중앙 조형물 자리 옆의 낮은 녹지대, 보도 쪽 보행 동선과 현관 방향의 흰색 횡단 띠를 분리했다. 정류장 쪽 길부터 현관까지 걷고 차로 양쪽에서 차량 폭을 확보할 수 있는지 검사한다.

## 동탄파라곤과 동탄SR GOLD PLAZA

동탄지성로 쪽의 두 출입구는 다른 건물에 속한다. [2025년 10월 정면](https://map.naver.com/p?p=SHCGDJYn-aEKZe_bYp-v0A,-79,-7,80,Float)과 [북쪽 사선](https://map.naver.com/p?p=1_0KeoLSDuoH5EBa9hBzXg,-114,-3,81,Float)을 함께 보면 가운데 가로수와 울타리가 둘을 나눈다. 북쪽 주차장입구 안쪽의 메가박스 표기는 [화성시 영화상영관 자료](https://www.data.go.kr/data/15073499/fileData.do?recommendDataYn=Y)에서 동탄지성로 11, 반송동 93-2로 확인했다.

- [동측 출구](https://map.naver.com/p?p=SHCGDJYn-aEKZe_bYp-v0A,-113,-6,63,Float)는 파라곤 동면 남단에서 95%, 4.2m로 추정했다. 검고 노란 문턱 옆에 낮은 벽과 별도 보행 경사로가 있다. [두 입구 사이](https://map.naver.com/p?p=SHCGDJYn-aEKZe_bYp-v0A,-78,-18,80,Float) 검은 울타리 뒤로 점자블록이 지난다.
- [서측 입구](https://map.naver.com/p?p=ukc1q_kUw8C3glq1RkFFWg,79,-9,48,Float)는 파라곤 서면 북단에서 8.8%, 6.6m로 추정했다. 왼쪽은 상가와 오피스텔, 오른쪽은 아파트 방향이다. 화살표 두 개가 모두 안쪽을 향한다. 보도 쪽 교차부는 진회색과 밝은 회색 블록이 번갈아 배치되어 있다.
- [SR골드프라자](https://map.naver.com/p?p=SHCGDJYn-aEKZe_bYp-v0A,-56,-6,64,Float)는 동면 남단에서 12.7%, 6.6m로 잡았다. 밝은 격자 포장, 점자블록, 낮은 돌말뚝을 반영했다.

## 노작로와 동탄지성로 건물 사이 통로

마젤란과 위버폴리스 서쪽은 맞은편 건물 모서리도 검사해 사이 공간에 배치했다. 아래 길이와 비율은 원본 지도에서 재현하기 위한 추정값이다.

- 노작로 177 마젤란은 [정면](https://map.naver.com/p?p=WRV33HwJI0KDiCXaiFGu7w,93,-4,48,Float)과 [다른 촬영 시점](https://map.naver.com/p?p=ilXx4VU0PCdeN2wHKhTAvw,91,-5,65,Float)에서 차단기와 석재 난간, 상점 끝에서부터 흰색과 회색 격자가 교대로 나오는 것을 확인했다. 서쪽 벽 남단을 지나 2.95m에 폭 5.3m로 놓았다.
- 동탄지성로 17 위버폴리스의 [서측 통로](https://map.naver.com/p?p=Aw2Moe9XSd0VuL76z8-Uow,139,-5,47,Float)는 파라곤의 주차장 입구와 분리되어 있다. 서쪽 벽 남단에서 4.4m 지나 폭 6m로 놓고 흰 보행 표시를 추가했다.
- 같은 건물의 [북면](https://map.naver.com/p?p=2GcXHd1UgA55n9g8581UAw,-173,-5,75,Float)과 [동쪽 사선](https://map.naver.com/p?p=nTcc54WLYl87OGI6fCfLRw,149,-7,80,Float)에는 따로 설치된 차고와 짧은 흰색 횡단 표시, 도로 위 노란 삼각 표시와 원형 덮개, 양옆의 안전콘과 낮은 돌말뚝이 보인다. 북쪽 벽 동단에서 22%, 폭 6.8m를 적용했다. 안전콘은 촬영 당시의 임시 시설일 수 있다.

스타즈호텔과 SR골드프라자의 개구부 중심은 구조 기둥에서 30cm 이상 떨어지도록 사진 추정 범위 안에서 각각 약 18cm와 9cm 조정했다. 마젤란과 위버폴리스 서측은 건물 모서리를 지나 열린 길로 검사한다. 다른 다섯 곳은 벽면 후퇴부까지 보이며 내부 순환은 확인되지 않았다.

## 노작로 호텔 네 곳의 골목과 동탄중심상가2길 북쪽 두 곳

한빛제2 공영주차장 건너편의 출입구는 [확장해 둔 보도](../../src/mobility/hanbitlot.cpp)의 꺾임을 따라간다. 벽에서 연석까지의 길이는 맵을 읽을 때 보정한 뒤 계산한다. 원본의 직선만 재사용하면 197번지 회전판 앞에 보도가 약 46cm밖에 남지 않는다. 보정 후 모형은 약 2.55m다. 사진에서 식별한 위치와 형태를 반영했으며 실제 측량값과 차이가 있을 수 있다.

| 위치와 거리뷰 | 적용한 형태 |
|---|---|
| [노작로 193 삼성프라자](https://map.naver.com/p?p=Wb9K2-tQMhyQyDkd6G9N0g,93,-7,52,Float) | 서쪽 벽 북단에서 14%, 폭 4.18m. 세로형 안내, 회색 입구와 노란 하부 보호대. |
| [노작로 195](https://map.naver.com/p?p=KlyhcqrHfvY_MWJfDfRL6g,105,-7,48,Float) | 북단에서 84%, 폭 4.14m. 인접한 193번지 앞과 구분되는 붉은 바닥, 검정·노랑 기둥, 원형 덮개와 주차장입구 세로 표지. |
| [노작로 197](https://map.naver.com/p?p=zFaz2tZ65h3i5NKFsYIGiw,91,-7,52,Float) | 북단에서 71%, 전체 폭 7.94m. 검은 석재 기둥을 사이에 둔 평평한 원형 회전판과 파란 주차면이다. 회전판 구동이나 이곳으로의 실제 입차는 구현하지 않았다. |
| [노작로 199](https://map.naver.com/p?p=CTcv8IbCrMQoPUiTLQGycA,142,-6,48,Float) · [정면](https://map.naver.com/p?p=Ixcj6dvZYS4krahL--ZOtQ,134,-5,44,Float) | 북단에서 15%, 폭 6.3m. 카페 바로 옆의 검은 입구, 가로 환기창과 기기함. 보도 턱의 기존 검정·노랑 방지턱을 한 개만 유지한다. |
| [동탄중심상가2길 29 세림프라자](https://map.naver.com/p?p=eUIKvAYfJBYrMK-FpTVQJQ,217,-7,56,Float) · [카카오 보완](https://map.kakao.com/?panoid=1214773928&pan=190&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 북면 동단에서 87%, 폭 4.2m. 배달 트럭과 적재물에 가려진 흰색 입구는 다른 달 사진에서 대조했다. 입구 중심은 보행 반경을 약 1m 초과한다. |
| [동탄중심상가2길 31 성진빌딩](https://map.naver.com/p?p=WOBh5Inn9sRNoxzVO7rK8A,195,-6,54,Float) · [카카오 보완](https://map.kakao.com/?panoid=1214773934&pan=182&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW) | 북면 동단에서 16.4%, 폭 3.98m. 녹색 진입부, 돌 화단과 흰색 상부 표지. 2026년 6월 네이버와 9월 카카오에서 호텔 표기가 다르다. 차로에는 공통으로 확인되는 주차장 표기를 넣었다. |

29와 31은 각각 건물이 물러난 깊이가 달라 같은 위치에서 보도가 시작되지 않는다. 보행 반경 500m는 유지했다. 반경 안에서는 양방향 이동을, 밖에서는 보도와 차로의 충돌 여유 및 시작 위치 금지를 확인한다. 차고 안의 주행과 차단기 작동이 있는 남광장 지하주차장과 구별한다.

## 동탄문화센터로 71번대 세 차고의 귀속 정정

2026년 6월 네이버 거리뷰에서 동쪽 차도에서 서쪽 벽을 보면 왼쪽이 남쪽이다. 한 사진에 나온 점포들이 다른 건물에 걸쳐 있어 가장 가까운 점포와 외벽 사이에 건물 틈이 있는지를 먼저 확인했다. [점포 조사표](../../assets/places/tenants.tsv)도 대조했다. 아래 폭은 사진에 비춰 잡은 모델 값이다.

- **연세프라자 71-17**. [갈색 Parking 아래](https://map.naver.com/p?p=pciCasRUej7WgbTursSf8g,-103,-23,95,Float)에 검정·노랑 문턱과 띠가 있다. [오른쪽 멸치국수](https://www.diningcode.com/profile.php?rid=09YYfKpS7kzT)가 71-17이고, 틈 건너 [황토가마삼겹](https://www.diningcode.com/profile.php?rid=XjqZxFKqdXuG)은 71-11이다. 따라서 입구는 35번 동면 남단에서 16.5%, 폭 3.78m로 잡았다. [석봉칼국수와 편의점](https://map.naver.com/p?p=h34SnHbi-5xjb1k1ZkXPIQ,-104,-7,80,Float)은 같은 건물의 북쪽 모서리다.
- **동진프라자 71-11**. [분홍 석재 기둥 옆](https://map.naver.com/p?p=dMHJHrWciHtDydty8NgYJA,-76,-10,87,Float)의 작은 차로와 유리벽이 붙어 있다. 왼쪽의 좁은 틈 너머는 [카츠백 동탄남광장점](https://www.katsubaek.com/)이 명시한 71-3이다. 출입구는 42번 동면 남단에서 10.8%, 폭 3.80m다. 점자블록과 황색 가장자리 차선을 입구 양옆에서 끊었다.
- **거산프라자 71-3**. [동쪽에서 카츠백을 보는 방향](https://map.naver.com/p?p=3ynVIDRYFPZRcyZ2ZG_jHw,-66,-7,80,Float)과 [롯데리아 쪽의 남면](https://map.naver.com/p?p=Fhta71U_wu0OFF_dIDhFKA,-29,-4,34,Float)을 구분한다. [남쪽 두 입구와 처마](https://map.naver.com/p?p=Fhta71U_wu0OFF_dIDhFKA,-42,-7,57,Float)를 비교했다. 옆 건물의 검은 입구와 별개로 48번 남면 서단에서 16.5%, 폭 3.72m의 한 차로를 둔다.

지하 연결 관계, 차고 공용 여부와 실제 결제 방식은 이 시점들로 판단할 수 없다. 세 차고는 벽 안으로 후퇴하며 내측의 충돌 경계는 유지했다.

## 북측 상가와 차고 사이 추가 보행선

[파라곤 주차장 서측](https://map.naver.com/p?p=ukc1q_kUw8C3glq1RkFFWg,79,-9,48,Float)에서 평행한 차단봉 두 개와 흰 P, 차선 화살표를 확인했다. [반대편 출구와 SR골드 출입구](https://map.naver.com/p?p=SHCGDJYn-aEKZe_bYp-v0A,-78,-12,64,Float)는 차단봉 한 개와 오른쪽의 주차장입구 표기로 구분했다. [위버폴리스 북면](https://map.naver.com/p?p=2GcXHd1UgA55n9g8581UAw,-173,-5,75,Float)에서는 상가 쪽 포장과 가로수 띠를 분리했다.

차도 가까이 있는 보도와 따로 매장 바로 앞의 연결부를 포장했다. 차고를 가로지르는 세 보행선은 각 방향으로 약 5cm씩 이동해 검사한다. 낮은 벽 옆을 지나는 파라곤 출구는 기존 경사로를 따라 검사한다. 건물 내부의 차단봉은 외관을 위한 고정물이다.

## 2026년 12월 21일 · 동탄플래티넘 북서쪽에서 한빛 주차장까지

2026년 6월 네이버 거리뷰 [횡단보도와 모서리](https://map.naver.com/p?p=mFuDuTNNRYvFEHnRHEcCrQ,120.91,-9.58,80,Float), [주차면과 일방통행 출구](https://map.naver.com/p?p=mFuDuTNNRYvFEHnRHEcCrQ,80.17,-18.86,80,Float), [남쪽에서 본 사거리](https://map.naver.com/p?p=CKtl5fQEgxKURXm4TSVVqQ,16,-8,77,Float), [북쪽 주차장 입구](https://map.naver.com/p?p=LJZ3llQkxD1oqh5uNyQlDw,-156,-5,59,Float)를 비교했다.

- 북서쪽 보도와 횡단보도가 완만하게 이어진다. 건물 중심의 거친 지형 높이를 짧은 구간에서 따라가면서 생겼던 인공 둔덕을 없앴다. 서쪽 횡단부에서 부지 기울기를 이어 받아 건물 네 면과 한빛 주차장 첫 줄까지 연결하고 북쪽 구간은 서서히 경사를 높였다. 동쪽 산지의 보정량에는 상한을 두었다.
- 일방통행 표시 오른쪽의 황색 사선, 주황색 탄력봉, 연석 아래 배수판, 남쪽 횡단보도 앞 맨홀 무리를 반영했다. 촬영 각도와 차량에 가린 부분을 고려해 배치와 크기, 포장 기울기는 추정했다. 지상에서 보이는 차고 진입부까지가 비교 범위다.
- 보행 가능 여부와 별도로 2길 끝 42m 구간의 7개 선, 주거동 둘레, 한빛 주차장 5개 선과 연결 도로 4개 구간에서 종단·횡단 경사를 확인한다. 일방통행로는 2.08m 차폭으로 중앙 및 좌우 0.5m 편위 통과와 탄력봉별 충돌체 중복도 확인한다.

### 북측 차고의 교통섬과 난간

네이버 2026년 6월 [정면](https://map.naver.com/p?p=LJZ3llQkxD1oqh5uNyQlDw,-156,-5,59,Float), [진입로 굽이](https://map.naver.com/p?p=Jdjou_CROoa_X1Lm-n6eRA,164,6,82,Float), [도로 건너편](https://map.naver.com/p?p=Wb9K2-tQMhyQyDkd6G9N0g,-132,15,79,Float)에서 차고를 마주 본 왼쪽 점포 옆의 은색 난간, 두 차로 사이의 파란 안내판, 차단기 바로 앞과 섬 끝의 탄력봉을 대조했다.

기존 좌우 배치를 바로잡고 안내판을 길이 방향으로 돌려 노란 선으로 감쌌다. 점포 앞 난간은 곡선부에서 짧게 꺾고 수직 살을 보강했다. 배수판 양 끝을 경사진 지면에 맞추고 안내판에는 일반 주차 표기를 썼다. 현행 요금은 확인하지 못했다. 차고 안쪽의 차량 통행과 정산은 이 지점의 검사 대상에서 제외했다. 입·출차로 폭, 중앙 안내판 양 끝과 탄력봉, 난간과 이전 위치의 통과 여부를 추가로 검사한다.

### 수성프라자와 이웃 경사로 사이의 보도

2026년 6월 네이버 거리뷰 [두 입구](https://map.naver.com/p?p=XKvOg6du1qHfvik9fic77A,11.36,-15.78,80,Float), [수성프라자 앞 배수구](https://map.naver.com/p?p=XKvOg6du1qHfvik9fic77A,39.78,-27.84,80,Float), [서쪽 사선](https://map.naver.com/p?p=qi4v6u3xTTeiMlz9WrgLLQ,42.37,-19.81,68,Float)을 대조했다. 두 입구 사이에 남은 좁은 보도는 양쪽 턱 낮춤 중 낮은 면을 적용해 높이가 튀던 부분을 연결했다. 밝은 경계석, 점형 블록과 유도선, 경사로의 부분 보수, 입출차 포장의 두 장씩 교차하는 줄눈과 색 차이, 도로 쪽 덮개와 집수구, 검정 말뚝의 반사띠와 위치를 조정했다. 보수 이력과 마모 원인은 확인하지 못했다. 점형 블록 길이, 기울기와 덮개 지름은 영상에서 추정했다.

보행로의 세 선을 양방향으로 확인하고 턱의 높이를 1cm 간격으로 검사한다. 길이 4.90m, 폭 2.06m인 직사각형의 직선 통과 영역 전체를 양쪽 입구의 세 차로에서 검사한다. 앞 범퍼가 보도 경계부터 건물 기준선 50cm 전까지 이동할 때 장애물과의 여유 하한을 기록한다. 차로 경계 여유는 별도로 계산한다. 기존 원형 검사와 정지 기준이 다르며 후자를 그대로 유지한다. 건물 안쪽의 연결 여부, 회전 궤적, 주차장 소유 관계는 이 검사로 판단하지 않는다.

### 동탄중심상가2길 16·12번 앞

네이버 2026년 6월 [16번 보행문 옆](https://map.naver.com/p?p=SihS3m01TIJ0xXZvAf878A,-128,-8,58,Float)과 [12번 진입부](https://map.naver.com/p?p=qi4v6u3xTTeiMlz9WrgLLQ,167,-8,63,Float), [겨울의 서쪽 상가 앞](https://map.naver.com/p?p=CQjYnqROC1CrbMxfNrqN0Q,-166,-7,80,Float)을 대조했다. 북쪽에서 봤을 때 왼쪽의 16번은 회색 보도, 넓은 점형 블록과 곡선 경계석, 입구 바로 앞의 밝은 돌과 어두운 그릴이 보인다. 12번은 탁한 적갈색 포장, 길을 가로지르는 가는 밝은 띠, 점포 옆 작은 덮개 두 개와 차도 쪽의 집수구가 보인다. 띠의 내부 구조는 확인되지 않아 기존 배수축을 유지하고 표면만 밝게 조정했다. 가운데 보도는 두 진입로와 구분해 덮개와 색이 다른 보수 구간을 두었다. 통행에 영향을 줄 수 있는 임시 쓰레기통과 광고물은 추가하지 않았다.

맞은편 수성프라자의 주행 흔적이 실경보다 선명하고 규칙적으로 보여 색 차이를 줄이고 포장에 따라 완만하게 변하도록 조정했다. 16·12번 두 차로도 직선 통과 영역 전체와 경계석 연결을 검사한다.

### 아이프라자와 리더스프라자 도로변 집수구

네이버 지도 거리뷰 [2026년 6월 두 입구](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,1,-8,80,Float), [차도와 보도 경계](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,1.4,-35.75,80,Float), [리더스프라자 쪽](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,25,-8,44,Float), [2024년 12월 겨울](https://map.naver.com/p?p=OQbkjnTCsjIzoiAcXq2a9Q,1,-8,80,Float)을 비교했다. 북쪽을 바라볼 때 오른쪽 리더스프라자의 사각 집수구가 두 차고 사이 보도에서 벗어나 진입부 왼쪽 차도에 있다. 게임에서는 첫 슬롯을 진입부 왼쪽 끝보다 64cm 안으로 옮겼다. 이 수치는 시야 비례로 정한 배치값이다. 아이프라자 차고 벽 앞의 긴 배수로는 유지했다.

[아이프라자 쪽](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-28,-7,74,Float)의 분홍빛 진입면과 붉은 사각부, 오른쪽 차고의 작은 회색 맞물림 블록, 점포 앞의 회색 보도와 밝은 사각 무늬, 중앙 보도의 어두운 가장자리와 손상된 황색 포장을 구별했다. 붉은 사각부의 용도는 확인하지 못했다. 수거함과 일시 적재물은 제외했다.

두 집수구의 일곱 슬롯과 지면 높이, 이전 리더스프라자 위치의 잔여 슬롯 유무를 생성된 정점으로 확인한다. 두 입구 모두 차체 직선 통과 검사에 포함한다. 굴절 진입과 내부 접속은 이 검사에서 다루지 않는다.
집수구에 황색 점선이 겹쳐 보여 도색 간격을 양쪽 배수구에 맞추고 프레임과 선의 이격도 검사했다.

### 동탄중심상가2길 북면 · 아인슈타인 타워와 로하스애비뉴

[2026년 6월 유리 출입부](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-151,-6,80,Float), [흰 기둥 앞 배수로](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,179,-10,25,Float), [두 진입면](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,163,-7,51,Float), [겨울 거리뷰](https://map.naver.com/p?p=OQbkjnTCsjIzoiAcXq2a9Q,-176,-8,39,Float)를 비교했다.

93번은 문턱 쪽 검은 배수로와 그 앞의 얇은 이음선을 구분했다. 긴 배수로를 보도 중간에서 건물 기준선 55cm 앞으로 옮겼다. 낮은 황흑 보호턱과 붉은 두 구간이 보이는 차단봉은 안쪽 외관의 일부다. 깊이와 높이는 사진 비례로 추정했고 지하 경사와 차단기 동작은 확인할 수 없어 기존 건물 경계에서 통행이 끝난다. 85번의 잔 블록과 93번의 육각 무늬 콘크리트, 두 점포 앞의 회색 석재 띠를 구분했다.

93번 유리면 앞의 붉은 덮개와 보도의 점형 블록 사이에는 돌바닥이 보인다. 유도블록의 끝은 사진에서 식별되는 위치에 유지했다. 점자블록에서 출입문 앞까지 160개 왕복 표본으로 경사와 이동을 검사한다. 배수로의 새 위치와 이전 위치, 차단봉의 붉은 띠 두 곳, 건물 경계와 두 차고의 직선 차체 여유도 확인한다.

### HOTEL J 골목 · 월드프라자와 그린프라자 동쪽

[남쪽에서 본 2026년 6월](https://map.naver.com/p?p=EsMySDDbLOToDdgi-LHCfQ,-31,-6,72,Float), [북쪽에서 본 같은 달](https://map.naver.com/p?p=98cvLxreqgRDow2K4ICVVQ,-101,-6,70,Float), [차도와 보도 경계](https://map.naver.com/p?p=98cvLxreqgRDow2K4ICVVQ,-116.94,-30.25,70,Float), [2024년 12월](https://map.naver.com/p?p=sc8YY03rEPrz1FQHosBdHA,-31,-5,77,Float)을 대조했다. 양쪽 보도의 유도블록 끝은 굽은 회색 돌에 닿는다. 월드프라자 쪽은 짙은 회색, 그린프라자 쪽은 밝은 회색 사각 포장이고 유리창 아래에는 흰 타일이 보인다. 보도 끝과 진입면 사이의 가로 이음돌, 차고 앞쪽의 어두운 가로살 배수로, 오른쪽 연석 아래의 작은 집수구와 끊긴 황색 차선을 각각 구분했다. 집수구 크기와 살 수는 사진 비례를 바탕으로 정한 표현이다.

첫 화면에서 새 포장이 기존 유도블록의 일부를 가렸다. 높인 유도블록을 사각 포장 바깥의 기존 격자까지 연장하고 양 끝의 위치와 높이를 검사한다. 집수구 슬롯 8개와 가로살 5개도 완성된 메시로 확인한다.

차량 경계는 기존 골목의 너비를 유지했다. 길이 4.90m, 폭 2.08m인 시험 차체의 뒷차축은 연석에서 2.15m 떨어진 위치에서 골목 쪽으로 반경 4.10m의 원호를 돈다. 앞뒤 차축 간격은 2.82m다. 차체 앞 끝이 골목 안쪽 약 7.57m에 닿을 때까지 382개 자세에서 회전한 차체와 고정물의 간격을 검사한다. 자세 사이의 최대 이동량 22mm를 빼서 보수적으로 계산하고 네 바퀴가 넘는 연석 높이를 따로 확인한다.

이는 한 가지 저속 우회전 경로의 기하 검사다. 연석에서 1.70m 떨어진 채로 반경 4.35m로 돌린 예비 검사에서는 기둥과의 간섭 가능성이 나왔다. 방향과 진입 위치에 관계없이 통과할 수 있다고 가정하지 않는다. 이동 차량 간 우선권과 지하 통행은 시험 범위 밖이다.

### 동탄지성로 · 삼현빌딩, 금정프라자, 케이엠타워

2026년 8월 네이버 거리뷰를 기준으로 차도 가장자리와 점포 쪽 문턱을 나눠 대조했다. 배수구 폭, 덮개 지름과 블록 개수는 사진 비례에 맞춘 모델 추정치다.

- [14번 삼현빌딩 정면](https://map.naver.com/p?p=q7LMDk7jCnafWXlFOpTxHg,23,-7,80,Float)과 [연석 사선](https://map.naver.com/p?p=q7LMDk7jCnafWXlFOpTxHg,61.91,-29.99,80,Float), [2024년 12월](https://map.naver.com/p?p=Luz4PNl3l0LOlsHgMLLTug,23,-7,74,Float)을 비교했다. 옅은 사각 포석, 오른쪽 원형 덮개 두 곳, 왼쪽 난간 끝의 어두운 그릴과 오른쪽 차도 집수구를 구분했다.
- [18번 금정프라자 정면](https://map.naver.com/p?p=-H_s2ocSeCIZXS9FzSCMCQ,41,-5,52,Float)과 [포장 확대](https://map.naver.com/p?p=-H_s2ocSeCIZXS9FzSCMCQ,41.08,-15.04,52,Float)에서 확인한 갈색 블록은 긴 면이 두 장씩 번갈아 꺾인다. 입구 가까이에는 밝은 포장, 왼쪽에 덮개 두 개, 소화전 쪽 연석에 짧은 붉은 도색을 넣었다.
- [20번 케이엠타워 정면](https://map.naver.com/p?p=2GcXHd1UgA55n9g8581UAw,28,-7,80,Float)과 [차도 경계](https://map.naver.com/p?p=2GcXHd1UgA55n9g8581UAw,4.33,-21.55,80,Float)에서 보이는 작은 밝은 포석, 옅은 황토색 중심선, 재포장 뒤 차선이 끊기는 부분과 오른쪽 집수구를 반영했다. 고깔 등 이동식 물품은 상시 배치 여부를 알 수 없어 제외했다.

차로부터 문턱까지 같은 2m 지형 격자를 사용한다. 플래티넘 쪽 경사를 먼저 반영한 뒤 동쪽 접점의 높이에 맞춰 보정한다. 소방서 앞에서는 완만하게 이행하고 한빛길과 북쪽 상가 앞에서는 변경량이 0이 된다. 경사 수치는 게임 지형의 값이며 현장 측량 자료는 없다.

| 건물 | 진입 방향 최대 경사 전 → 후 | 좌우 바퀴 사이 최대 경사 전 → 후 |
|---|---:|---:|
| 삼현빌딩 | 8.33 → 3.52% | 6.17 → 3.50% |
| 금정프라자 | 18.75 → 2.99% | 9.43 → 3.63% |
| 케이엠타워 | 18.33 → 2.96% | 11.11 → 3.74% |

차축 중심에서 좌우로 각각 86cm 떨어진 두 경로를 120구간씩 검사한다. 접지면의 높이 변화, 보도 양방향 통행, 집수구의 살과 차선 간격, 건물 쪽 배수로의 중복 여부와 지형 정점의 높이를 점검한다. 이 검사는 차고 앞까지의 직선 접근을 다룬다. 건물 내부 경사로와 회전 진입은 포함하지 않는다.

## 반송119안전센터 남쪽 출동로

[2026년 6월 동쪽 확대](https://map.naver.com/p?p=PgKaqVLtT1A46vcSxnaaOw,2,-7,64.69,Float)와 [2024년 12월 닫힌 셔터](https://map.naver.com/p?p=t7ZNxqEcyCFvV3J4j44Hag,2,-7,80,Float)를 대조했다. 세 개구부에 앞뒤로 뻗은 짧은 황색선이 두 쌍, 두 쌍, 한 쌍으로 나뉜다. 다섯 대의 정지 위치를 따로 잡고 동쪽의 어두운 포장 보수 흔적도 표현했다. 차량의 종류와 주차 상태는 시점에 따라 달라진다.

[2026년 8월 서쪽](https://map.naver.com/p?p=KolgblTNjAJcJgEOtcS5Zw,28,-7,80,Float)과 [동쪽](https://map.naver.com/p?p=Sm3JKD91TWwDqW41TUKgmg,2,-7,80,Float)에서는 서쪽 붉은 연석, 흰 점선과 실선, 보행로 안쪽의 횡단 배수로와 집수구, 사각 틀이 있는 원형 덮개와 옆 덮개를 구분했다. 8월에는 차도 포장이 어둡고 소방차출동로만 보인다. [9월 카카오맵 로드뷰](https://map.kakao.com/?panoid=1215011006&pan=22&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 차도 쪽 주정차금지를 다시 확인해 두 줄 모두 유지했다.

실측 높이가 없어 게임 지형에서 배수 방향을 정했다. 차도와 차고 사이의 낮은 띠에 배수로를 두고 문 앞이 더 높도록 다듬었다. 출동선마다 양쪽 1m에 바퀴를 두고 지면을 240구간씩 따라갔다. 배수로 기준으로 문 앞은 최소 7.65cm, 도로 경계는 최소 7.03cm 높다. 가장 큰 종단 경사는 2.71%, 양 바퀴 사이 경사는 3.66%다. 보도 횡단과 차고 앞까지 직선 통과를 확인했다. 차고 내부, 실제 출동차의 회전과 교통 통제는 검사 범위에 포함되지 않는다.

## 반송119 사거리에서 금정프라자까지의 바깥 차로

2026년 8월 네이버 거리뷰의 [횡단보도 쪽 차로 경계](https://map.naver.com/p?p=KolgblTNjAJcJgEOtcS5Zw,-83.06,-42.59,80,Float)와 [금정프라자 앞 재포장 끝](https://map.naver.com/p?p=-H_s2ocSeCIZXS9FzSCMCQ,-20.41,-32.14,64.69,Float)을 대조했다. 짙은 노면은 연석 옆 한 차로에만 나타난다. 흰 차선부터 콘크리트 배수 띠까지 색을 바꾸고, 금정프라자 차량 입구 왼쪽에서 끝냈다. 케이엠타워 쪽 차도에 원형 덮개를 추가하고, 포장 위로 겹치던 황색 가장자리 선과 보도 쪽으로 뻗던 우회전 화살표를 걷어냈다. 주정차금지 표시는 9월 로드뷰를 근거로 유지했다.

[서쪽 소화전](https://map.naver.com/p?p=KolgblTNjAJcJgEOtcS5Zw,-52.04,-14.07,80,Float)과 [왼쪽 현관](https://map.naver.com/p?p=KolgblTNjAJcJgEOtcS5Zw,-7.43,3.53,80,Float)을 기준으로 붉은 연석을 늘리고 문 쪽으로 포장과 보행 지면을 연장했다. [오른쪽 모서리](https://map.naver.com/p?p=Sm3JKD91TWwDqW41TUKgmg,2,-7,80,Float)도 둥근 경계석과 경고용 점자블록을 구분했다. 출동로 동쪽에 잔디로 보이던 끊어진 바닥을 메웠다. 동쪽은 설비를 두는 좁은 띠라 통과 동선으로 간주하지 않았다.

첫 적용에서는 기존 접속부에 맞춘 차도가 횡단보도 앞에서 너무 좁아졌다. 아래 사거리 작업에서 차도 폭과 정지선을 수정했다. 사거리 건너편 재포장과 고정 설비는 별도로 다룬다.

### 지면과 표시 검사

포장 삼각형 1,416개의 무게중심과 각 변의 중점을 실제 보행 지형과 대조했다. 지면 위 8.4~10.0mm에 그려졌고 도색 447개 표본의 가장 낮은 지점도 포장 표본의 최대 높이보다 10.3mm 높았다. 이 간격은 그리기 순서를 위한 게임 내 수치다. 실제 지형 높이와 차선 충돌에는 영향을 주지 않는다. 왼쪽 현관 방향으로 세 경로를 왕복한 600개 표본이 통과했고 최대 경사는 2.77%였다.

## 반송119안전센터 사거리 동쪽 횡단보도

[네이버 거리뷰 2026년 8월 소방서 쪽](https://map.naver.com/p?p=KolgblTNjAJcJgEOtcS5Zw,-52.04,-14.07,80,Float)과 [운전자 쪽](https://map.naver.com/p?p=KolgblTNjAJcJgEOtcS5Zw,-83.06,-42.59,80,Float)을 보면 바깥 차로의 새 포장에 횡단보도 도색이 없다. [카카오맵 2026년 9월](https://map.kakao.com/?panoid=1215011006&pan=22&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에서 사거리 방향으로 한 지점 이동해 보니 검은 포장에도 흰 줄이 이어진다. 소방서 쪽 턱 옆 빗물받이, 두 줄의 황색선과 꺾이는 점자블록도 확인했다. 도색은 9월을 기준으로 했다.

기존 횡단보도 중심은 교차로 안에 있어서 양끝 모두 연석에 닿지 않았다. 원본 지도의 직선 연석이 시작되는 곳으로 중심을 약 5.8m 옮겼다. 소방서 쪽 3개 차로와 반대쪽 2개 차로를 합해 약 13m를 건너도록 했다. 정지선은 교차로로 들어오는 세 차로에만 그린다. 연석을 낮춰 모서리의 두 점자블록을 연결했다. 폭과 위치는 게임 지형에서 정한 근사치다.

첫 시험판에서 B의 가로수 생성기가 예전 횡단보도 위치를 참조해 남쪽 점자블록에 나무 한 그루와 보호틀을 놓았다. 실제 보행이 옆으로 밀렸다. 도색과 식재가 같은 횡단보도 목록을 사용하도록 수정하고 남쪽 입구 전폭의 41개 위치를 추가로 확인했다. 공개 미리보기의 대칭 차도에는 기존 횡단 위치와 연석을 유지했다.

세 경로를 양방향으로 각 220걸음씩 이동했다. 보도에서 맞은편 보도까지 1,320걸음의 최대 경사는 6.48%였다. 세 경고블록의 꼭짓점 64개가 모두 보도에 있고, 양끝 연석 상단도 지면과 대조했다. 연장한 포장의 삼각형은 1,464개이며 도색 902개 표본과 최소 10.3mm 차이가 났다. 차량과 보행자의 동시 신호 제어는 이 검사에 포함하지 않는다.

## 반송119안전센터 서쪽 보도와 동탄반석로

[네이버 거리뷰 2026년 8월 사거리](https://map.naver.com/p?p=PQYi69VxIqLHOTY3Kth5fQ,9.94,-6.6,80,Float)와 [모서리](https://map.naver.com/p?p=PQYi69VxIqLHOTY3Kth5fQ,59.06,-21.82,80,Float)에서는 검게 포장한 차로에 둥근 덮개 세 개가 보인다. 모서리 보도에도 큰 덮개가 있고 점자블록이 두 방향으로 이어진다. [6월 북쪽을 향한 사진](https://map.naver.com/p?p=TV4wMvjGM5oYXCGNMymblQ,9.94,-6.6,80,Float)에서 회색 보도 위에 비스듬히 나란한 덮개 두 개와 그 너머 작은 덮개를 확인했다. [반대 방향](https://map.naver.com/p?p=TV4wMvjGM5oYXCGNMymblQ,-171.39,-17.25,80,Float)과 [외벽 아래](https://map.naver.com/p?p=TV4wMvjGM5oYXCGNMymblQ,121,-31.94,80,Float)에서도 포장 색과 보도 끝의 흙, 노란 선, 배수구를 대조했다.

원본 연석의 두 직선이 만나는 지점에서 보도와 유도선이 함께 꺾이게 했다. 턱 뒤에 화강석, 회색 보도블록, 군데군데 진한 삽입 블록, 폭이 좁은 경계석과 흙을 그렸다. 흙의 안쪽 끝은 소방서의 비스듬한 벽을 따라가며 가까이 다가가면 경계에 흩어진 잎이 보인다. 빗물받이의 틈 11개와 둥근 덮개 7개를 별도로 검사한다. 덮개의 크기와 위치, 포장 무늬, 흙 색과 배수 경사는 현장 실측이 아닌 추정이다.

연석에서 건물 쪽으로 1.32m, 2.10m, 2.60m 떨어진 세 선을 각각 약 37.5m씩 양방향으로 걸었다. 같은 구간을 변경 전후에 비교했다. 최대 종단 경사는 13.497%에서 8.501%로 낮아졌고 횡단 경사는 12.595%에서 1.815%로 낮아졌다. 수정 후 3,000걸음에서 통행 간섭이 없었다. 횡단 경사는 모서리의 낮은 턱을 지나 두 바깥 경로에 걸쳐 계산했다. 첫 시험에서 북쪽 상가 인근 차로까지 급경사가 생겨 평탄화 폭을 좁혔다. 인접 차로 4,230개 표본에서 최대 경사는 4.03%였다. 시각 요소는 원본 지도에만 추가했다.

## 동탄반석로 북쪽 차로와 중앙분리 난간

[네이버 거리뷰 2026년 6월 북행](https://map.naver.com/p?p=TV4wMvjGM5oYXCGNMymblQ,9.94,-6.6,80,Float)에서 나란히 쓰인 50 두 개, 중앙분리 난간과 황색선을 확인했다. [북쪽 골목으로 한 지점 더 이동한 사진](https://map.naver.com/p?p=SZJva0k9Wv8lDjaqq6uI7A,9,-6.6,80,Float)에는 바깥 차로의 직진·우회전 겸용 화살표가 보인다. [반대 방향](https://map.naver.com/p?p=SZJva0k9Wv8lDjaqq6uI7A,-128.89,-15.2,80,Float)의 난간은 검은 기둥과 황색 띠, 가로대 세 줄, 볼트로 고정한 받침으로 구성된다. [남행 정지선](https://map.naver.com/p?p=dOnQjN0AoVkyGwlisuW09w,30.43,0.22,80,Float)에서는 정지선이 분리대 서쪽 세 차로만 막는다. 바깥 차로의 짧은 덧포장과 맨홀도 확인했다.

기존의 좌우 각 세 차로 대신 소방서 쪽 두 차로와 반대편 세 차로를 그렸다. 원본 도로의 두 굴곡에서 이음부가 벌어지지 않게 양쪽 접선을 사용했다. 종방향 차선은 보행 횡단 구간 앞에서 끊고, 지주는 횡단보도 밖에서 시작한다. 북쪽 골목 너머의 노상주차 경계는 기존 차선과 잇는 임시 전이 구간이다. 난간·노면표시의 간격과 길이, 차로 폭과 위치는 실측값이 아니다.

- 첫 시험에서는 지형 보정이 남행 차로에서 끝났다. 정지선 부근부터 북쪽 골목 앞까지 5개 차로에서 641곳씩 같은 위치를 대조했다. 5cm 간격으로 잰 종단 경사의 최대치는 12.28%에서 8.38%, 좌우 바퀴 간격을 1.66m로 가정한 횡단 경사의 최대치는 34.49%에서 3.00%로 낮아졌다.
- 두 번째 시험에서 움직이는 차량의 최대 차축 접지 오차가 기존 20mm 기준을 넘어 26.79mm에 이르렀다. 북행 차량이 교차로를 지나는 동안 좌우 바퀴가 서로 다른 경사로 올라가던 지점을 찾아 보정 폭을 조절했다. 재검사한 최대 오차는 16.98mm다.
- 차로 중심에 반경 1.31m의 원을 놓아 3,205곳에서 간섭이 없었고 열 번째 표본마다 고정 충돌선과 대조한 최소 여유는 74.70cm였다. 난간의 연속성 641곳, 횡단보도 폭과 길이를 따라 451곳, 지주 받침 19개, 도로 덮개 세 개, 두 속도 표시를 검사했다. 교차로 안쪽과 북쪽 골목 이후의 경사는 위 최대치 집계에 포함하지 않았다.

## 반송119안전센터 후문과 농협 사이 진입로

[2026년 6월 네이버 거리뷰 입구](https://map.naver.com/p?p=SZJva0k9Wv8lDjaqq6uI7A,120.06,-10.9,80,Float)에서 양쪽 흰 가장자리 선과 소방서 쪽의 노란 구동함, 내려간 흰색·붉은색 막대를 확인했다. [남쪽 보도](https://map.naver.com/p?p=SZJva0k9Wv8lDjaqq6uI7A,148.01,-10.5,80,Float)에서는 보도의 회색 포장이 모퉁이까지 이어지고, 점자 유도선은 진입로 양쪽 경고블록에서 끊긴다. 빗물받이는 가로등 남쪽 도로 가장자리에 있다. [은행 쪽에서 본 모퉁이](https://map.naver.com/p?p=K5x9YF67hnoApEXmiBtQxw,146.24,-14.43,80,Float)에서는 타일 사이 짙은 삽입 블록과 점포 바닥의 돌 경계를 대조했다.

기존 진입로 중심선은 소방서 후면 벽과 겹쳤다. 원본 지도와 두 건물의 외곽은 유지하고, 실행 시 소방서 후벽을 따라 폭 3.39m의 통로를 만들었다. 연석의 첫 점과 마지막 점을 함께 바꿔 은행 모퉁이에서 이전 연석이 진입로를 가로막지 않도록 했다. 차단기는 닫힌 상태로 보행과 차량의 진입을 제한한다. 통행 권한과 안쪽 주차 운영은 확인하지 못했다. 통로 폭과 차단기 위치, 경사, 배수구 치수는 사진과 원본 지도에서 추정했다.

차량이 꺾이는 구간의 지형을 국소적으로만 낮춘 첫 시험에서는 본선 종단 경사가 12.71%까지 커졌다. 본선에서 하강을 일찍 시작하고 후문 앞을 완만하게 해 진입로와 본선의 높이를 함께 맞췄다.

- 후문 앞 3개 보행선에서 양방향 768걸음을 검사했다. 통로 중심 251곳에서 좌우 차륜 간격 1.64m 기준 최대 횡경사는 4.80%, 종단 경사는 2.52%였다. 중심과 연석 사이에서 연석 반폭 10cm를 뺀 최소 거리는 1.595m였다.
- 차단봉 31곳, 경고블록 양쪽과 빗물받이 살 10개를 따로 확인했다. 동탄반석로 본선의 기존 3,205개 표본에서 종단 최대 8.58%, 횡단 최대 3.00%를 기록했다. 소방서 앞 기존 3,000걸음의 최대 종단 경사는 8.93%였다.
- A 단독 빌드와 기본 동작, 자동 검증, 진입로 주변 검사를 통과했다. 전체 모빌리티 검사는 기존 단독판과 동일한 테라스·SM·시장·상가 전면 9개 항목에서 실패했다. B 11차까지 적용한 시험판에서는 모빌리티 전체 및 출입문 1,036곳과 진입로 50쌍이 통과했다.

## 아인슈타인타워 서쪽 보도

[2026년 6월 네이버 거리뷰 정면](https://map.naver.com/p?p=K5x9YF67hnoApEXmiBtQxw,98.38,-16.25,80,Float)에서 농협과 이삭토스트 사이에 비스듬히 놓인 둥근 점검구 두 개, 점포 앞 경계의 벗겨진 보수 자국과 점자 유도선을 확인했다. [동탄떡방 쪽](https://map.naver.com/p?p=K5x9YF67hnoApEXmiBtQxw,65.23,-20.96,80,Float)에는 네모난 덮개가 보인다. [북쪽을 향한 사진](https://map.naver.com/p?p=K5x9YF67hnoApEXmiBtQxw,34.94,-24.25,80,Float)과 [은행 앞 모서리](https://map.naver.com/p?p=K5x9YF67hnoApEXmiBtQxw,139.66,-14.3,80,Float)를 대조해 연석을 따라 밝고 어두운 삽입 블록과 점포 경계석을 이었다. 재료의 색, 보수 흔적과 경사, 점검구의 크기와 위치는 추정치다. 북쪽 코너의 이륜차와 도색은 이 변경에 포함하지 않았다.

- 보도와 점포 사이가 급하게 꺾이는 곳을 바로잡았다. 첫 보정은 이웃 횡단부 22개 지점에서 경사 기준을 넘었다. 건물 쪽일수록 지형을 일찍 원래 높이에 연결해, 이웃 도로의 기존 4,230개 표본에서 최대 경사가 7.76%에서 4.14%로 돌아왔다.
- 보도 세 줄에서 양방향으로 2,058걸음을 검사했다. 최대 종단 경사는 8.39%, 횡단 경사는 2.07%였다. 유도선 중심에서 25cm마다 확인한 고정 장애물과의 최소 여유는 보행 반경 29cm를 빼고 57.95cm였다. 양끝을 포함한 유도선 이음부 53곳, 원형 덮개 두 개와 각형 덮개의 돌기 여덟 줄도 검사했다.
- A 단독 빌드와 기본 동작, 자동 검증 및 해당 구간 검사를 통과했다. 단독 전체 검사는 기존과 같은 9개 항목이 실패했다. B 12차와 함께 시험한 원본 지도에서 모빌리티와 건물 검사, 차량 연결 50곳과 출입문 1,036곳이 통과했다.

## 아인슈타인타워 북서쪽 횡단부

[동탄반석로에서 본 골목](https://map.naver.com/p?p=ME3_ek99HKzeiXqAx6lPuw,157.77,-19.9,78,Float)과 [동탄중심상가2길에서 본 모서리](https://map.naver.com/p?p=bzkS0bn_65Z3fQ6Vclw_sw,-121.9,-24.31,78,Float), [통신 매장 앞](https://map.naver.com/p?p=bzkS0bn_65Z3fQ6Vclw_sw,-144.09,-33.66,78,Float)의 2026년 6월 네이버 거리뷰를 대조했다. 건물 서면에서 오던 점자블록이 사선으로 돌아 횡단 방향으로 갈라진다. 낮아진 연석 뒤에 검은 볼라드 네 개가 서 있다. 차도에는 흰 횡단선 바로 앞에서 끊기는 황색 이중선과 원형 덮개 두 쌍이 보인다.

원본의 북면 외벽과 연석 사이는 사진보다 넓다. 건물 위치를 유지하고 포장과 꺾이는 구간을 그 폭에 맞췄다. 경사와 시설물 간격, 덮개 크기, 도색과 마모 정도는 추정했다. 정차 차량과 이륜차는 사진의 해당 위치에 고정하지 않았다.

- 첫 보정에서는 모서리 기울기가 최대 11.29%로 커지고 북측 통행 검사 22곳이 기준을 넘었다. 높은 지형은 유지하고 두 보도 사이의 오목한 부분을 채웠다. 양방향 세 줄 2,346걸음에서 최대 8.86%, 기존 북측 도로 4,230개 표본에서 최대 6.12%였다. 기존 직선 구간은 2,058걸음에서 최대 8.39%였다.
- 횡단부 세 줄의 장애물 거리를 10cm 간격으로 확인해 보행 반경 29cm를 빼고 최소 17.15cm가 남았다. 시험판에서 건물 출입문 1,036곳, 차량 진입로 50쌍, 출동 경로 1,670곳을 검사했다. 동시 주차 시험에서 차량 네 대가 함께 움직이는 동안 최소 차간 여유는 33.73cm였다.
- A 단독은 빌드와 기본 동작, 자동 검증 및 현장 검사를 통과했다. 단독 전체 모빌리티 검사는 기존과 같은 아홉 항목에서 실패했다. B 12차까지 합친 원본 지도 시험판은 전체 모빌리티·건물·진입부·자동 검증을 통과했다. 같은 15개 시점을 대조해 연석 옆에 들쭉날쭉 남은 이전 포장과 덮개의 붉은색을 한 차례 더 조정했다.

## 아이프라자 남서쪽 횡단부

네이버 거리뷰의 2026년 6월 촬영분에서 [동탄반석로 쪽 정면](https://map.naver.com/p?p=ME3_ek99HKzeiXqAx6lPuw,78.13,-19.77,78,Float), [골목 입구](https://map.naver.com/p?p=ME3_ek99HKzeiXqAx6lPuw,113,-8,78,Float), [횡단선 반대편](https://map.naver.com/p?p=bzkS0bn_65Z3fQ6Vclw_sw,-27.7,-20.29,78,Float), [정산기와 첫 주차면](https://map.naver.com/p?p=bzkS0bn_65Z3fQ6Vclw_sw,9.72,-22.51,78,Float), [옷가게 방향](https://map.naver.com/p?p=bzkS0bn_65Z3fQ6Vclw_sw,38.85,-12.52,78,Float)을 대조했다. 기존 두 기둥을 가느다란 기둥 네 개로 바꾸고 황색 경고 블록과 유도선을 건물 모따기 앞에서 이었다. 횡단보도 바깥 이중선은 낮아진 연석 앞에서 끝난다. 골목에는 단선이 이어지고 보도와 물길에 원형 덮개가 하나씩 있다. 첫 주차면 앞에는 보호대가 달린 파란 정산기가 보인다.

연석은 반경을 8.5m로 추정해 24구간으로 나눴다. 같은 원호로 차도와 보행 영역을 계산하고, 48구간의 포장을 외벽에 맞춰 잘랐다. 경고 블록의 길이, 기둥 간격과 높이, 원형 덮개의 지름은 실측값이 아니다. 낮·비·눈을 포함한 같은 15개 화면으로 대조해 받침 위 기둥을 가늘게 하고 전면 반사판을 붙였다. 대로 쪽 주차열, 가로수와 상가 진열대는 별도 작업이다.

- 연석 241곳에서 경계 양쪽 38cm의 차도 판정이 맞았다. 원호와 지도에 넣은 선분의 최대 편차는 4.6mm였다. 세 줄 양방향 1,440걸음에서 최대 경사는 3.80%였다. 횡단부 양쪽 경로에서 반경 29cm를 제외한 기둥까지의 최소 여유는 20cm였다. 북측 상가 거리의 26,200걸음과 통과 검사 5,175건은 오류가 없었다.
- 경고 블록을 넓혔을 때 가운데에 이음매가 없어 건물 쪽 횡단부 검사에서 한 건이 실패했다. 경고선 길이 5.4m를 유지한 채 30cm 단위로 나눴다. B 13차를 합친 원본 지도 시험판의 출입문 1,036곳과 차량 진입부 50곳에서 실패가 없었다.
- A 단독의 빌드와 기본 동작, 자동 검증이 통과했다. 전체 이동 검사에서 변경 전부터 실패하던 아홉 항목은 같은 결과였다. B 13차를 합친 시험판에서는 전체 이동, 건물, 차량 진입부와 자동 검증이 모두 통과했다.

## 동탄반석로 아이프라자 앞 택시 대기열

[2026년 6월 교차로에서 본 대로](https://map.naver.com/p?p=ME3_ek99HKzeiXqAx6lPuw,50.44,-12.17,78,Float) 한 장으로는 일반 주차면과 구별하기 어려웠다. 네이버 거리뷰에서 [첫 차량의 표시등과 빗물받이](https://map.naver.com/p?p=EyOV8j9vkzCpGKWzcEXcug,92.91,-29.8,78,Float), [신한은행 앞](https://map.naver.com/p?p=pKjuSHCFt70-PAL6yd7m3Q,90.22,-13.61,78,Float), [북쪽에서 돌아본 대기열](https://map.naver.com/p?p=vhqejMZSaAwcSUnSjrj-DA,144.99,-10.37,78,Float), [승차대](https://map.naver.com/p?p=vhqejMZSaAwcSUnSjrj-DA,94.5,-14.39,78,Float)를 대조했다. 차로 옆에 남북으로 이어지는 줄은 택시가 대기하는 곳이다. 실제 차량 번호 및 광고는 재현하지 않았다.

- 기존 모서리의 접선에서 시작해 차도와 보도를 같은 높이 격자에서 조정했다. 보도에는 식재 띠와 사이의 승차 공간, 격자형 배수구, 점자 유도선을 연결했다. 통행 차로 두 줄, 마름모 두 쌍, 중앙의 검정·노랑 난간과 흰 대기 구획을 배치했다. 비교 후 이중 황색선을 첫 구획 앞에서 끊었다.
- 여섯 대의 대기 택시는 정차 상태다. 지붕 표시등은 차체 윗면에 맞추고 영업용 색상 번호판과 함께 바퀴 지지면에 맞춰 기울인다. 구획 간격 5.72m, 대기 수량과 차종, 포장색 및 마모 정도는 현장 사진에 맞춘 추정값이다. 건물 외장, 관목, 유리 승차대와 벤치는 B의 후속 작업이다.
- 초기 최대 횡경사 3.204%가 검사 상한을 넘어서 도로에서 보도까지 경사가 변하는 구간을 앞당겼다. 원본 지도 기준 세 줄 양방향 4,200걸음에서 최대 종단 경사 3.57%, 횡경사 1.85%였다. 두 차로에서 4.90×2.06m 차량을 직선으로 통과시킨 영역과 고정 장애물의 최소 여유는 99.8cm였다. 택시 여섯 대의 양옆을 막고 차체 안에서 시작할 수 없는지도 확인했다. 운행 중 차선 변경과 택시 출발은 검사 범위에 포함하지 않았다.
- 15개 동일 시점에서 A 18차와 A 19차를 비교했다. A 단독은 빌드, 기본 동작, 자동 검증을 통과했고 전체 이동 검사에서는 기존과 동일한 아홉 항목이 실패했다. B 13차를 합친 시험판은 전체 이동, 건물, 진입부, 자동 검증을 통과했다. 출입문 1,036곳과 차량 진입부 50곳에서 오류가 없었다.
- 같은 시험판의 숨김 창에서 첫 입력부터 1920×1080, MSAA 4배, 축소 텍스처로 두 코스를 측정했다. 코스마다 9개 지점, 5,400프레임이다. 승강장 평균 59.9998fps, p99 16.7214ms, 최장 17.8706ms였다. 남서쪽 모서리는 평균 60fps, p99 16.7322ms, 최장 17.7503ms였다. 총 10,800프레임에서 25ms 초과는 없었다. 지오메트리 버퍼는 92개에서 94개가 됐고 모든 지점에서 비디오 메모리에 있었다. 실제 모니터 표시 시각은 측정하지 않았다.

## 동탄반석로 서쪽 상가와 주차장 앞 횡단보도

2026년 6월 네이버 거리뷰의 [택시 승강장 건너편](https://map.naver.com/p?p=ME3_ek99HKzeiXqAx6lPuw,-33,-5.73,78,Float), [남쪽 모서리](https://map.naver.com/p?p=DhDqisoynNCh4uVtmGLaXw,-67.48,-10.01,78,Float), [횡단보도 방향](https://map.naver.com/p?p=DhDqisoynNCh4uVtmGLaXw,-33,-5.73,78,Float)과 [진입부 정면](https://map.naver.com/p?p=bB3UQ1X95yeKjJFRXc-ToA,-67.48,-10.01,78,Float)을 비교했다. 도로를 등지고 서면 왼쪽의 붉은 점포 옆으로 블록을 깐 진입로가 있고, 오른쪽에는 식재를 사이에 둔 별도 차단기가 보인다. 이 두 입구의 소유 관계와 지하 연결은 확인하지 못했다.

- 이전 지형에서는 왼쪽 진입로 중앙을 따라 도로에서 22m 들어가는 동안 약 2.45m 높아졌다. 노면을 이어 주고 입구에서 약간 내려가게 조정해 같은 두 지점의 높이 차이를 약 −0.10m로 줄였다. 이 값은 모델에서 정한 경사다. 현장 높이와 차로 폭은 실측하지 않았다.
- 보도와 자전거도로가 꺾이는 위치에 맞춰 연석을 낮추고 곡선 경고블록과 직선 유도선을 붙였다. 붉은 포장, 자전거 그림, 검정 볼라드와 주황 규제봉, 횡단선 23줄, 철제 덮개와 가로 배수로를 추가했다. 두 진입로에 걸치던 황색선을 끊었다.
- 왼쪽 입구에는 세로 표지, 백색 보행 띠, 석재 옹벽, 상부 간판과 보호봉, 가림막 아래의 짧은 진입 공간을 만들었다. 500m 이동 한계를 유지해 안쪽은 벽으로 닫았다. 오른쪽 표지의 제한 높이를 왼쪽에 적용하지 않았다. 이 입구는 기존 지하주차장 차량 시뮬레이션에 연결하지 않았다. 오른쪽 별동과 차단기, 식재, 상가 외관은 후속 범위다.
- A 19차와 20차를 각각 B 15차에 합쳐 같은 시점 15곳에서 비교했다. 원본의 보행 검사 5,520보에서 최대 종단 경사 1.91%, 횡경사 1.49%였다. 낮춘 연석의 높이와 안내봉 9개, 개구부 양옆의 벽 및 경계, 배수 슬롯 96칸과 노면 표기를 검사했다.
- 두 차로에서 4.90×2.06m 차량을 직진시킬 때 모서리 2,688표본이 이동 반경과 포장 안에 있었다. 차량이 지나가는 전체 영역에서 고정 장애물까지 최소 여유는 48.0cm였다. 높이 제한봉 아래는 모델 지면에서 최소 2.32m였다. 진입 회전과 실제 지하 진로는 별도 검사가 필요하다.
- 처음에는 왼쪽 입구로 들어갔다 돌아 나오는 두 경로에서 109프레임 동안 보행자 중심과 벽 사이의 거리가 기준 29cm에 최대 약 2mm 모자랐다. 124번 건물 모퉁이에 생긴 틈을 닫도록 옹벽 앞면을 도로 쪽으로 46cm 옮겼다. 문제를 재현한 978과 979 경로는 각각 600프레임씩 이동 검사에 포함했다. 9개 경로 5,400프레임을 다시 검사해 잘못된 위치와 이동 반경 이탈이 모두 0건임을 확인했다.
- A 단독에서도 통합본의 보행 접촉 계산과 같은 조건으로 검사하려고 반올림 오차에 0.1mm 여유를 둔 기존 공통 변경 `179e3eb`을 별도 커밋 `aa9de39`로 가져왔다. 통합본의 공통 코드에는 차이가 없다.
- A 단독은 빌드, 기본 동작, 자동 검증을 통과했고 전체 이동 검사에서는 직전과 똑같은 아홉 항목에 오류가 있었다. 주행 차축과 지면의 최대 오차는 10.69mm에서 11.91mm로 늘어 20mm 미만 기준을 충족한다. B 15차와 합친 시험판은 전체 이동·건물·진입부·자동 검증을 통과했다. 출입문 1,036곳과 차량 진입부 50곳에서 실패가 없었다.

## 동탄1동 행정복지센터 차단기와 북쪽 보도

2026년 6월 네이버 거리뷰의 [지하 입구 정면](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-65.27,-9.23,78,Float), [횡단선과 수목섬](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-95.18,-7.27,78,Float), [두 입구 사이](https://map.naver.com/p?p=bB3UQ1X95yeKjJFRXc-ToA,-27.03,-8.97,78,Float), [보도 복귀부](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-30.01,-13.77,78,Float), [주차면과 센터 출입구](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-27.03,-8.97,78,Float), [반대 방향](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-95.18,-7.27,78,Float)을 대조했다. 건물 이름은 출입구 상단에서 확인했고, 높이 표지는 이 입구에만 적용했다.

- 원본의 도로 끝과 148번 건물 앞을 잇던 오르막을 완화하고, 횡단보도에서 보도로 복귀하는 연석과 두 줄의 경고블록, 유도선, 붉은 자전거도로를 연결했다. 입구 앞에는 가로 배수로와 사각 빗물받이, 철제 덮개, 두 줄의 규제봉을 배치했다.
- 갈색 곡면 지붕과 지지대, 2.2m 제한 표지, 주황색 구동함, 흰색과 붉은색을 번갈아 칠한 차단봉, 측벽과 보호대를 만들었다. 문구는 식별되는 안내 내용을 줄여 표현했다. 폭과 깊이, 경사와 부품 치수는 화면 비례와 충돌 여유를 고려한 모델 값이다.
- 차단기는 내려간 상태로 고정했다. 기존 건물 벽과 500m 이동 한계가 안쪽에 걸쳐 있어 지하 진로는 열지 않았다. 지상 주차면은 모두 이동 한계 밖에서 보이는 배경이다. 일반 세 면 중 양쪽 두 면에 차를 놓고 가운데 한 면과 파란 장애인 구획 및 승하차 공간을 비웠다. 센터 외벽과 개별 현수막, 수목은 별도 건물 작업으로 남아 있다.
- 변경 전후 통합 시험판의 점포 출입문을 대조했다. 기존 1,036개 중 입구 자리에 생성되던 상점 문 한 곳이 없어졌고 나머지 1,035개의 위치는 같았다. 해당 위치는 거리뷰에서 지하주차장으로 확인된다.
- 보행 1,440보에서 최대 종단 경사 2.25%, 횡경사 1.40%를 기록했다. 4.90×2.06m 차체의 직선 접근에서 모서리 328표본과 전체 통과 영역을 검사했다. 정지 시 고정물 최소 여유는 37.1cm다. 첫 시험에서 표지 아래가 좁아 표지 높이를 조정했다. 최종 표지 하단과 접근부 포장 사이의 보수적인 높이 차이는 2.228m였다.
- 경사로가 첫 번째 주차면까지 영향을 주면서 바퀴 접지 오차가 최대 20.10mm로 나타났다. 경사 범위를 줄인 뒤 해당 차는 4.01mm 이내, 전체 주차 차량은 9.59mm 이내로 들어왔다. 기존 검사 허용치는 15mm다.
- 중앙 난간 옆에서 지도의 원형 경계로 위치를 되돌릴 때 보행자 중심이 난간에서 29cm 이내로 들어갔다. 공통 코드 `b3fcf1f`에서 경계 보정 뒤 접촉을 재검사한다. 동일한 두 경로 1,200프레임의 난간 접촉 89회 중 잘못된 위치는 41프레임에서 0프레임으로 줄었다. 새 아홉 경로 5,400프레임의 잘못된 위치와 이동 반경 이탈도 0건이었다.
- A 단독 빌드와 기본 동작, 자동 검증은 통과했다. 전체 이동 검사에서는 직전과 같은 아홉 항목에서 오류가 발생했다. A 21차와 B 15차를 합친 원본 지도 시험판에서는 빌드, 기본 동작, 자동 검증, 이동, 건물 및 진입부 검사가 모두 통과했다.

## 아인슈타인타워 북면 점포 앞부터 차고까지

네이버 지도 거리뷰 2026년 6월 [점포 앞](https://map.naver.com/p?p=bzkS0bn_65Z3fQ6Vclw_sw,161,-15,37,Float)과 [모서리](https://map.naver.com/p?p=bzkS0bn_65Z3fQ6Vclw_sw,-156.76,-9.44,64.69,Float)에서 점자선이 통풍함과 가로수의 건물 쪽을 지나며 분홍 매장 유리 아래에 밝은 돌이 이어지는 것을 확인했다. [반대편 시점](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-115.3,-17.78,80,Float)과 [차고 앞](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-151,-6,80,Float)에서는 유리문 앞 붉은 덮개, 경고블록, 정산기 사이의 순서를 확인했다. 차량이 가린 구간의 줄눈과 개별 블록은 보이는 양끝을 기준으로 추정했다.

- [보도](../../src/mobility/tower_walk.hpp)는 원본 외벽과 연석 사이에 맞췄다. 매장 쪽에는 밝은 판석 두 줄을, 차도 쪽에는 어긋난 회청색 블록을 깔고 교체한 돌, 가장자리 얼룩과 어두운 줄눈을 구분했다. 원본에서 모서리 쪽 도로와 벽 사이는 약 9.88m다. 실측 자료가 없어 실제보다 넓어 보이는 여백과 건물 위치는 그대로 뒀다.
- 모서리와 차고 앞에 따로 있었던 점자선을 이었다. 연석에서 2.83m 떨어진 유도선을 차고 쪽 2.08m에 맞춰 완만하게 구부렸다. 차로를 가로지르지 않고 기존 경고블록에서 끝난다. 두 이격 거리와 경사, 마모는 모델에서 정한 값이다.
- 연석과 벽 높이를 먼저 읽고 보도 안쪽의 불룩한 부분을 완화했다. 첫 시험은 유도선을 따라갈 때 횡경사가 2.00%까지 줄었지만 인접 횡단보도의 종단경사가 8.33%로 늘어 기존 6.5% 기준을 23곳에서 넘었다. 횡단보도 쪽 높이를 최대 6cm 남겨 보정한 뒤 통로 4,230표본에서 최대 6.18%, 기준 초과 0건이었다.
- 직전 통합본과 같은 보행 2,814표본에서 유도선 주변 최대 종단경사는 7.18%에서 5.78%, 횡경사는 5.31%에서 2.27%로 줄었다. 양쪽 매장으로 오가는 560표본에서 최대 경사는 6.86%에서 3.69%로 줄었다. 유도선과 양옆 52cm에서 표본 간격 4cm 이내로 이동했다. 이 세 경로에서 보행 반경을 빼고 남는 고정물 여유는 최소 45.97cm다. 더 바깥의 연석 쪽 보행선은 별도로 B의 11.55cm 기준을 확인했다.
- [이동 검사](../../qa/mobility/northshops.hpp)는 실제로 그려진 유도선의 양끝과 폭, 높이, 빠진 구간을 검사한다. 보도 중앙의 공백은 12.55m에서 1mm 미만으로 줄었다. B 16차를 적용한 동일 조건에서 삼각형은 3,800개 늘고 묶음은 1,345개로 같았다. 기본 빌드와 자동 검증을 통과했고 A 단독의 기존 이동 오류 9항목은 유지됐다. A 22차와 B 16차를 합친 원본 시험에서는 이동, 건물, 차량 진입부 검사를 모두 통과했다.

## 아이프라자 남면 모서리에서 지하주차장까지

네이버 지도 거리뷰 2026년 6월 [횡단보도에서 정산기 방향](https://map.naver.com/p?p=bzkS0bn_65Z3fQ6Vclw_sw,9.72,-22.51,78,Float), [차고에서 점포 방향](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-51.57,-15.95,80,Float)과 [두 차고 앞](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-13.34,-22.89,80,Float)을 대조했다. 보도 모서리와 차고 사이에는 회색 바닥, 파란 정산기와 차고 앞의 작은 붉은 사각 포장이 보인다. 차량과 나무에 가려진 점자선의 세부 경로와 개별 블록의 교체 흔적은 보이는 양끝을 참고해 추정했다.

- [모서리 유도선](../../src/mobility/northshops.cpp)의 끝을 고정해 두던 방식에서 [차고 경고판과 보도](../../src/mobility/courts.cpp)의 위치에 맞춰 길이를 정하도록 바꿨다. 마지막 블록을 진입부에 맞춰 잘라 양 모서리의 폭과 높이를 이었다. 기존 약 99cm의 단절은 블록 줄눈 폭인 약 1mm로 줄었다. 차가 드나드는 곳은 비워 뒀다.
- 점포 앞 보도가 차고로 갈수록 넓어져 사각 포장을 외벽 방향에 맞게 잘랐다. 바깥쪽과 보행선 아래에 색이 바랜 돌과 짙은 돌을 섞고, 점포 앞 판석과 어두운 줄눈을 분리했다. 기존 정산기, 붉은 사각 포장, 진입부 턱과 배수로를 유지했다.
- [검사](../../qa/mobility/northshops.hpp)는 실제로 그려진 두 유도선의 양쪽 모서리 간격을 각각 측정한다. 중앙과 양옆 42cm의 세 줄을 오가는 2,400걸음에서 최대 경사는 3.89%였다. 보행 반경을 제외한 고정물까지의 여유는 최소 54.18cm였다. 모서리의 기둥과 진열대를 지나는 경로는 별도 검사한다.
- 원본 지도에서 B 17차와 결합한 시험본으로 동일한 21개 시점을 비교했다. 삼각형은 1,284개 늘고 묶음은 1,345개로 같았다. A 단독 빌드, 기본 검사와 자동 검증은 통과했고 이동 검사에는 기존 9개 오류 항목이 그대로 남았다. 통합 시험본에서 빌드와 기본 검사, 자동 검증, 이동, 상가와 차량 진입부 검사를 모두 통과했다.

## 아이프라자와 리더스프라자 사이의 높아진 연석

네이버 지도 거리뷰에서 2026년 6월 [두 차고](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-13,-22.89,80,Float), [가운데 원형 덮개와 경계석](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-13,-22.89,53.75,Float), [오른쪽 집수구와 골목](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-1.03,-15.31,47.19,Float), [서쪽 진입면](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-38.23,-7.14,45,Float)을 확대해 비교했다. 두 차고 사이 경계석은 가운데가 높고 양쪽 차량 진입면을 만나면서 낮아진다. 도로 가장자리에는 밝은 콘크리트 물길이 이어지며, 노란 점선은 그 바깥 아스팔트 위에 있다.

- [차고 포장](../../src/mobility/courts.cpp)의 앞쪽 블록과 굽은 경계석이 같은 연석 높이를 따르게 했다. 턱 뒤의 틈을 메우고 두 곡선 바깥은 각 차고의 포장색으로 마무리했다. 회색 바닥을 뒤쪽 골목 입구까지 연장하고 덮개 옆 짙은 돌과 마모된 황색 블록, 안쪽의 어두운 보수 구간을 구분했다. 수거함과 배관 배치는 이번 범위에서 제외했다.
- 물길의 이음매와 하류 쪽 균열, 양쪽 철제 배수판에 가로살을 넣었다. 기존 집수구의 위치와 일곱 개 세로 틈은 그대로다. [노란 점선](../../src/mobility/northshops.cpp)을 물길에서 떼어 냈다. 가장 가까운 선 가장자리와 물길 사이는 모델에서 약 2.94cm다. 원본 건물 간격, 두 진입로 폭, 보행·차량용 지형 격자는 유지했다. 턱 뒤 경사면은 연석에 맞춘 시각 요소이며 마모와 줄눈은 추정이다.
- [회귀 검사](../../qa/mobility/northshops.hpp)에서 두 진입로와 중앙 보도를 연석 안쪽 1.14m, 1.85m, 2.65m로 왕복했다. 2,160걸음의 최대 지형 경사는 3.86%였다. 차도 표시와 집수구 사이의 평면 여유는 아이프라자 26.04cm, 리더스프라자 17.88cm였다. 가로살 6개의 정점, 경계석과 보도 접점 및 골목 쪽 끝을 확인했다.
- 같은 27개 시점에서 낮과 야간, 비와 눈 조건을 비교했다. 원본 지도와 B 17차에서 삼각형은 706개 늘고 묶음 1,345개와 충돌체 11,301개는 유지됐다. A 단독은 기본 동작과 자동 검증을 통과했고 이동 검사의 기존 9개 오류 항목은 남았다. 통합 시험본은 빌드와 기본 동작, 자동 검증, 이동, 건물 및 진입부 검사를 통과했다.

## 리더스프라자 앞 주차면과 유도선

네이버 지도 거리뷰 2026년 6월 [서쪽 차고 앞](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,25,-8,44,Float)과 [흰색 차 뒤](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,68.42,-8.84,44,Float), [반대편에서 본 주차선](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,-34.82,-17.63,77,Float), [동쪽 차고](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,32,-6,77,Float)를 대조했다. 주차면 양끝의 파란 정산기와 보호대, 서쪽에서 접힌 주황색 봉 하나와 동쪽의 봉 세 개를 확인했다.

- [노상 주차](../../src/mobility/northshops.cpp)에 흰색 경계선 한 면을 넣고 그 구간의 노란 점선을 비웠다. 정산기의 검정과 노랑 보호대 바깥에 스테인리스 난간을 둘렀다. 접힌 봉은 지면에 두고 세워진 봉만 통행을 막는다. 주차면 길이 6.21m는 기존 노상 주차 기준이고, 희게 보이는 차량은 기존 SUV 모델로 대체했다. 정산기는 고정 모형이다.
- [보도](../../src/mobility/courts.cpp)에는 회색 네모 포장과 밝은 교체석을 깔았다. 기존에 유도선이 끝났던 곳부터 다음 차고 직전까지 약 6.93m를 더 이었다. 유도선의 길이와 동쪽 경고블록 위치는 차고 양끝과 기존 덮개를 기준으로 정했다. 가려진 구간의 포장 무늬와 마모, 기둥 간격은 추정이다. 가로수와 점포 집기는 이번 작업 범위에서 뺐다.
- 첫 시험 화면에서 원형 덮개와 경고블록이 겹쳐 블록을 점포 쪽으로 15cm 옮겼다. [보행과 배치 검사](../../qa/mobility/northshops.hpp)는 유도선 24개 구간의 실제 정점, 정산기와 보호대 두 쌍, 세워진 봉 네 개와 주차 차량 한 대를 확인한다. 세 보행선에서 왕복 2,400걸음 중 막힘이 없었다. 최대 경사는 3.46%, 보행자 반경 외 최소 여유는 16.3cm, 유도선 최대 이음 간격은 2.02mm 이하였다.
- A 단독 빌드와 기본 검사, 자동 검증을 통과했다. 이동 검사에서 A 24차에 있던 9개 오류 항목은 동일했다. B 17차와 합친 시험본은 보행, 상가, 차량 진입 및 자동 검증을 통과했다. 원본 지도에서 삼각형은 22,272개 늘고 그리기 묶음은 하나 늘었다. 낮과 밤, 비와 눈을 포함한 27시점을 비교했다.
- B 18차 통합 후 정산기 옆에서 회전하며 달리는 추가 이동 검사 1023번의 프레임 번호 225에서 검사가 중단됐다. 같은 입력을 재생하면 난간 끝과 차체 사이에서 보행자 반경 29cm가 최대 1.99mm 침범됐고 1023번 166프레임, 1025번 23프레임이 유효하지 않았다. 은색 난간 앞 끝을 정산기 전면에 맞춰 14.4cm 뒤로 옮겼다. 기존 경로와 충돌 반경을 유지한 9곳 5,400프레임과 별도로 양쪽 끝을 네 방향으로 도는 2,400프레임에서 위반이 없었다.

## 시티플러스 지하주차장 입구와 동쪽 보도

네이버 지도 거리뷰 2026년 6월 [주차장 입구](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,64.3,-14.39,77,Float), [동쪽 물길](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,52.29,-16.57,64.69,Float), [포장 확대](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,52.29,-16.57,53.75,Float)와 [건널목 방향](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,126.64,-40.64,77,Float)을 비교했다. 밝은 판석의 긴 방향은 차고 안쪽을 향한다. 차고 동쪽에 검은 빗물받이와 파란 정산기가 있고 어두운 차량, 흰 차량 순으로 서 있다.

- [진입부와 물길](../../src/mobility/courts.cpp)에 세로 판석, 줄눈, 바퀴가 지나는 두 줄과 짧은 마모 자국, 양쪽 연석과 이어지는 곡면을 반영했다. 콘크리트 물길이 철제 틀에 닿고 격자 위에 가로살을 놓았다. 노란 점선은 물길 바깥 아스팔트에 놓았다. 동쪽 보도에 두 줄의 경고블록을 놓고 그 끝부터 기존 유도선까지 이었다. 차단기와 입구 폭은 그대로다.
- [노상 주차](../../src/mobility/northshops.cpp)는 기존 세 면 중 한 면이 차고와 겹쳐 빠지고 한 면이 비어 있었다. 차고 끝과 연석 곡선을 기준으로 두 면과 정산기를 다시 배치했다. 첫 시험에서 마지막 점선과 흰 주차선이 닿아 점선을 줄였다. 차체 색이 모델 재질을 따르므로 어두운 차와 흰 차를 각각 기존 차량으로 대체했다. 실경의 이륜차와 수거함은 이번 범위에서 제외했다. 포장의 치수, 마모와 틀 내부 살 개수는 시각적 추정이다.
- [회귀 검사](../../qa/mobility/northshops.hpp)는 차고에서 두 번째 정산기 너머까지 보행 3열을 왕복한다. 3,000걸음에서 막힘이 없고 최대 경사는 2.68%, 반경을 뺀 여유는 39.84cm였다. 길이 4.90m, 폭 2.06m인 차량의 외곽을 차단기 50cm 앞까지 직선으로 이동시켰을 때 최소 여유 하한은 34.46cm였다. 이동 가능한 차고 깊이를 늘리거나 차단기를 열지는 않았다.
- 정산기 2대와 차량 2대, 배수구 세로살 7개와 가로살 3개, 노란 점선 3개를 확인했다. 실제 정점에서 점선과 물길은 최소 5.68cm, 흰 주차선과는 9.60cm 떨어졌으며 유도선 이음 간격은 최대 2.01mm였다.
- A 단독은 빌드, 기본 동작과 자동 검증을 통과했다. 이동 검사에서 기존 9개 오류 항목은 동일했다. B 18차를 포함한 통합 시험본은 이동, 상가, 차량 진입, 자동 검증을 통과했다. 27개 시점에서 비교하고 9개 회전 보행 경로 총 5,400프레임에서 이탈이 없었다. 원본 지도에서 삼각형은 21,484개, 그리기 묶음은 한 개, 충돌체는 네 개 늘었다.

## 리더스프라자 동쪽의 배달 스쿠터

2026년 6월 네이버 거리뷰 [시티플러스 쪽](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,64.3,-14.39,77,Float)과 [낮은 연석 쪽 확대](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,52.29,-16.57,64.69,Float)에서 같은 차량과 노란 실선, 주황색 시선유도봉을 대조했다. 특정 시점에 정차한 차량이고 주차 구획이나 상시 배달 장소라는 근거는 없다.

- [배치](../../src/mobility/northshops.cpp)는 동쪽 정산기와 차고 사이의 아스팔트로 한정했다. 주차 구획의 흰색 끝선과 차고 앞 점선 사이에 노란 실선을 잇고 유도봉의 열린 받침을 경사진 고무와 볼트로 마감했다.
- [차체](../../src/mobility/trim.cpp)는 기존 스쿠터의 낮은 발판을 살려 검정 외장과 미끄럼 방지 홈, 기울어진 앞 유리, 배기구 덮개, 어두운 적재함과 닳은 뚜껑을 더했다. 같은 차축 기준으로 기울이고 뒷바퀴 바깥으로 나오는 적재함도 충돌 검사에 넣었다. 앞 유리는 실경보다 불투명하다. 차종과 치수, 위치는 추정이다.
- [접촉 검사](../../qa/mobility/northshops.hpp)에서 도로와 보도 양쪽 여섯 번의 접근을 확인했다. 차체와 보행 중심 간격은 58.17cm, 적재함에 먼저 닿는 두 경로는 61.01cm였다. 차고 진입부까지 2.09m, 연석까지 15.89cm, 유도봉 받침까지 35.88cm 이상 남았다. 보행선 왕복 280걸음, 북측 보도 26,200걸음과 진입부 두 곳의 회전 보행 10,800프레임에서 막힘이 없었다.
- 원본 지도 27개 시점에서 맑은 날과 눈·비가 오는 조건을 비교했다. B 18차 포함 시험본은 이동, 상가, 주차장 진입과 자동 검증을 통과했다. A 단독은 기본 동작과 자동 검증을 통과했고 이동 검사의 기존 9개 오류 항목은 그대로였다.

## 시티플러스 맞은편의 주차면과 보도

2026년 6월 네이버 거리뷰 [길 전체](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,127.74,2.28,77,Float), [정산기와 배수구](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,162.91,-21.66,64.69,Float), [서쪽 주차면](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,-135.27,-53.92,77,Float), [차고 쪽](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,-122.94,-11.51,77,Float)을 대조했다. 정산기를 둘러싼 쇠난간과 점자 유도선, 주황색 시선유도봉 세 개와 주차 차량 네 대를 확인했다.

- [남쪽 보도](../../src/mobility/northshops.cpp)는 85번 차고 쪽의 유도선과 기존 보도 유도선이 겹쳤다. 차고 쪽 마지막 블록에서 이어지도록 고치고 회색 포장과 보수 흔적을 추가했다. 첫 번째 정산기 옆에 빗물받이와 콘크리트 물길을 놓았다.
- 원본 지도의 85번 진입부와 동쪽 횡단보도를 유지해 네 면의 길이를 각 5.83m로 잡았다. 첫 시험에서 맨 서쪽 한 대가 빠졌다. 도로가 휘는 곳이라 주차면 중앙과 실제 차량 위치의 노면 판정이 달랐다. 주차할 실제 위치에서 검사하도록 고쳤다. 실경과 비교해 차량 종류와 색, 주차선 길이와 정산기 간격에는 차이가 있다.
- [보행과 배치 검사](../../qa/mobility/northshops.hpp)에서 주차 차량 4대, 난간이 있는 정산기 2대, 유도봉 3개와 배수구 살 10개를 확인했다. 3열 왕복 3,900걸음의 최대 경사는 2.71%, 보행 반경을 제외한 최소 여유는 16.34cm였다. 양쪽 정산기 앞에서 방향을 틀며 달린 2,400프레임에서 막힘은 없었다.
- B 18차를 포함한 시험본은 27개 시점을 비교하고 세 구간 회전 이동 16,200프레임, 기본 동작과 이동, 상가, 차량 진입, 자동 검증을 통과했다. A 단독은 빌드, 기본 동작과 자동 검증이 통과했다. 이동 검사는 이전 9개 오류 항목이 동일하게 남았다.

## 124번 상가 옆 보도와 식재 경계

2026년 6월 네이버 거리뷰의 [모서리와 배관 아래](https://map.naver.com/p?p=bB3UQ1X95yeKjJFRXc-ToA,-91.35,-3.6,14,Float), [설비함 앞](https://map.naver.com/p?p=DhDqisoynNCh4uVtmGLaXw,-67,-11.6,20,Float), [주차장 쪽](https://map.naver.com/p?p=bB3UQ1X95yeKjJFRXc-ToA,-67.48,-10.01,78,Float)을 대조했다. 적갈색 자전거길과 상가 사이에 누런 갈색 포장, 관목 밑의 흙, 측면 유리 앞의 낮은 돌 마감이 보인다. 포장 패턴과 폭, 턱 높이는 사진을 바탕으로 근사했다.

- [서쪽 보도](../../src/mobility/west_apron.hpp)에서 설비함 양옆과 나무 두 곳의 흙을 따로 남기고 짧은 방향을 번갈아 포장을 깔았다. 주차장 쪽으로 돌아가며 배관까지 낮은 돌을 이어 붙였다. 건물의 기존 충돌선과 보행 지형은 유지했다.
- 첫 시험에서는 돌 색이 너무 밝고 사각형으로 배치한 낙엽 간격이 일정했다. 포장의 색 차이를 줄이고 식재 끝에서 한 칸을 물렸다. 작은 낙엽의 길이와 각도는 위치별로 고정했다. 실제보다 설비함 옆 관목 폭이 좁아 흙이 더 많이 보인다.
- [회귀 검사](../../qa/mobility/northshops.hpp)는 실제 생성된 면의 위치와 높이, 흙 129칸, 돌 마감 10칸, 나무와 설비함 아래 다섯 지점을 확인한다. 세 줄의 보행로를 왕복해 2,160걸음을 검사한다. 원본 지도에서 B 19차와 함께 44개 시점을 촬영하고 27개 지점 회전 이동 16,200프레임의 유효 위치를 확인했다. A 단독에서 이전과 동일한 이동 오류 9개 항목이 남았다.

## 동탄반석로 서쪽의 돌기둥과 검은 스쿠터

2026년 6월 네이버 거리뷰의 [교차로에서 본 앞바퀴](https://map.naver.com/p?p=DhDqisoynNCh4uVtmGLaXw,-33,-5.73,78,Float), [주차장 쪽에서 본 적재함과 돌기둥](https://map.naver.com/p?p=bB3UQ1X95yeKjJFRXc-ToA,-67.48,-10.01,78,Float), [설비함 쪽 사선](https://map.naver.com/p?p=DhDqisoynNCh4uVtmGLaXw,-67.48,-10.01,78,Float)을 대조했다. 이동식 차량의 위치는 촬영 당시의 예시다. 번호와 탑승자의 정보는 재현하지 않았다.

- [서쪽 모서리](../../src/mobility/west_apron.hpp)에 두 줄의 어두운 띠와 닳은 하단이 있는 원기둥 두 개를 세우고 고정 봉 아래 옅은 보수판을 놓았다. 적재함은 시티플러스의 은색 뚜껑과 구별해 [검은 뚜껑과 밝은 패드](../../src/mobility/trim.cpp)를 적용했다. 판석과 덮개의 높이, 스쿠터의 각도와 앞 유리 색은 추정이다.
- 첫 시험에서 스쿠터 앞바퀴와 횡단선 끝이 겹쳐 보였다. 모서리 곡선을 따라 흰 선의 시작부를 조정하고 바퀴가 지나가는 쪽에 작은 균열을 추가했다. 바퀴와 적재함의 충돌을 구분하고, 횡단선 끝과 차량의 가장 앞쪽 사이에 횡단선의 폭 방향으로 17.52cm를 남겼다.
- [보행 회귀 검사](../../qa/mobility/northshops.hpp)는 돌기둥 사이와 차고 쪽을 양방향으로 1,280걸음 걷고 차체와 적재함에 양쪽에서 총 네 번 접근한다. 반경 42cm를 뺀 차고 쪽 보행선의 최소 추가 여유는 4.83cm다. B 19차를 포함한 시험 사본에서 36개 지점 회전 이동 21,600프레임, 출입문 1,035개, 차량 진입부 50곳과 접근 표본 1,670개를 통과했다. A 단독 이동은 이전 9개 오류 항목이 남았다.

## 두 주차장 사이의 수목섬

2026년 6월 네이버 거리뷰의 [상가 차고에서 본 경계](https://map.naver.com/p?p=bB3UQ1X95yeKjJFRXc-ToA,-27.03,-8.97,78,Float), [행정복지센터 진입부 정면](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-65.27,-9.23,78,Float)과 [횡단보도 방향](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-95.18,-7.27,78,Float)을 대조했다. 주차 안내판에서 꺾인 연석을 따라 낮은 관목이 이어지고 안쪽으로는 더 높은 수풀과 흙이 보인다.

- [진입부 사이의 흙과 낮은 관목](../../src/mobility/civic_gate.hpp)은 현장 사진에 보이는 높이 차이를 기준으로 만들었다. 흙 높이와 관목 폭은 추정치다. 잔디가 시작되는 부분은 높이를 낮추고 보행 경로와 수풀 사이의 여유를 검사했다. 큰 나무의 위치와 수관은 별도 확인이 필요하다.
- 첫 시험에서 남은 [연석의 바깥쪽 틈](../../src/mobility/curbs.cpp)은 인접한 두 조각의 실제 방향으로 윗면과 옆면을 이어 메웠다. 원본 지도에서 이번 구간의 볼록한 이음새 일곱 곳에 적용했다.
- [양방향 검사](../../qa/mobility/northshops.hpp)에서 차고 옆과 규제봉 뒤쪽을 1,152걸음 걸었다. 반경 42cm를 뺀 최소 여유는 4.00cm였다. 원본 지도에서 B 19차와 합친 시험 사본은 27개 지점의 회전 이동 16,200프레임 및 자동 검증을 통과했다. A 단독 검사는 직전과 같은 이동 오류 9개 항목이 남았다.

## 동탄1동 행정복지센터 자전거 표시 옆의 덮개

2026년 6월 네이버 거리뷰에서 [센터 현관과 주차선](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-27.03,-8.97,78,Float), [차고 쪽에서 본 보도](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-30.01,-13.77,78,Float), [반대 방향](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-95.18,-7.27,78,Float)을 대조했다. 주차선과 자전거길 사이 회색 띠에 긴 적갈색 덮개가 보인다. 덮개의 용도는 확인되지 않았다.

- 흰 선과 자전거길 사이에 회색 띠를 남기고 자전거 표시를 붉은 포장 중앙에 맞췄다. 모서리를 깎은 테두리, 짙은 두 홈과 엇갈린 마름모꼴 돌기를 지면 경사에 맞춰 그렸다. 1.39m 길이, 색과 표면 무늬는 사진 비례를 참고해 정했다. 이동 높이나 충돌체는 바꾸지 않았다.
- 자전거 표시와 붉은 포장 가장자리 사이에 3.26cm, 덮개 바깥의 보수면과 이웃 포장 및 주차선 사이에 최소 3.70cm를 남겼다. 검사에서 돌기 101개, 두 홈, 자전거 그림 40개 획과 바닥에서의 높이·간격을 확인한다.
- B 20차의 나무와 수풀에 맞춰 차고 사이 식재를 양옆으로 나눴다. 줄기 중심 반경 25cm 안에 낮은 관목의 잎 꼭짓점이 들어오는지도 확인한다. A 단독에서 처음 발견한 잎 두 점을 해소하고 기존 단독판의 아홉 구간 오류가 그대로임을 대조했다. 지상 주차면과 센터 계단은 이동 한계 밖이어서 외관 위주로 비교했다.

## 횡단보도에서 청사 보도로 돌아오는 모서리

네이버 거리뷰 2026년 6월의 [차고와 보도 모서리](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-30.01,-13.77,78,Float), [주차면에서 횡단보도 방향](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-95.18,-7.27,78,Float)과 [차고 정면](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-65.27,-9.23,78,Float)을 대조했다. 차고 옆의 사각 빗물받이는 주차선과 떨어진 아스팔트 위에 있다. 회색 보도 끝에는 두 줄의 경고블록이 연석을 따라 조금씩 어긋나며 놓여 있다. 한 방향에서만 보이는 큰 그림자는 바닥에 그리지 않았다.

- 차고 옆 빗물받이를 주차선에서 떼어 내고 연석 앞에 폭 44cm의 테두리와 금속 살 10개를 배치했다. 녹이 슨 가장자리와 닳은 중심부의 색을 나눴다. 세부 치수, 마모 형태와 색은 사진에서 추정했다.
- 모서리 곡선을 따라 첫 포장재를 비스듬히 재단해 붉은 포장이 연석을 침범하던 부분을 고쳤다. 회색 가장자리와 보도블록을 연결하고 점형 두 줄과 선형 블록의 이음새를 맞췄다. 선형 블록의 무늬는 보행 방향을 따른다.
- 빗물받이와 가장 가까운 두 연석 구간, 점형과 선형이 맞닿는 두 블록의 경계, 유도선 방향을 검사한다. 세 줄에서 양방향으로 720걸음 이동해 경사와 통과 여부를 확인한다. 이 지점에서 확인한 36개 카메라 위치는 원본 이동 반경 안이다.

## 행정복지센터의 횡단보도 표지 기둥

2026년 6월 네이버 거리뷰에서 [두 표지의 앞쪽](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-95.18,-7.27,78,Float)과 [기둥 뒷면](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-30.01,-13.77,78,Float)을 대조했다. 보도 모서리의 갈색 기둥에 원형 주정차금지와 횡단보도 표지가 붙어 있다.

- 점자블록 바깥에 받침판과 볼트, 세로 홈이 있는 기둥과 고정 띠를 배치했다. 보행자 그림, 둥근 표지와 한글은 도로용 도형으로 그려 상가 간판 칸을 사용하지 않는다. 치수와 각도, 사진에 가린 뒤쪽의 고정부는 추정했다.
- 이동 반경이 끝나는 자리라 보행 가능한 세 방향에서 기둥에 접근한 뒤 다시 빠져나오는 검사를 추가했다. 표지 하단은 모델 지면에서 2.17m, 기둥 중심부터 접근 정지점까지는 약 44.2cm다. 길가 화단과 현수막 지지대는 아직 반영하지 않았다.

## 청사 보행로 가장자리의 화단과 가로등

2026년 6월 네이버 거리뷰 [장애인 주차면 앞](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-27.03,-8.97,78,Float), [차고 입구에서 본 화단](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-30.01,-13.77,78,Float)과 [기둥의 아랫부분](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-95.18,-7.27,78,Float)을 대조했다.

- 연석에서 보도블록 세 줄을 비워 갈색 흙, 안쪽 낮은 돌 경계와 성긴 식재를 연결했다. 흙은 보도 양 끝에서 포장 높이로 낮아진다. 분홍색과 노란색 꽃은 횡단보도 쪽에 두고 멀어질수록 가지가 드러나는 관목으로 바꿨다. 수종과 길이, 높이는 사진에서 추정했다.
- 회보라색 지주 셋 사이의 천 두 장은 기울기, 주름과 처짐이 다르다. 식별되는 머리글만 남겼다. 읽히지 않는 작은 글은 흐린 인쇄 자국으로 단순화했다. 사진 속 일시적인 행사를 현재 안내로 해석하지 않는다.
- 기둥 위로 가로등 팔과 삼각 보강재를 이었다. 낮과 초저녁을 따로 대조했다. 하부 충돌체는 표지 기둥 하나만 사용한다. 조도와 등기구 치수는 실측하지 않았다.
- 모델에서 화단은 이동 반경 밖이다. 지주가 반경 안으로 들어오지 않는지와 흙 높이, 천 아랫단, 가로등 위치, 황색 유도선까지 남은 81cm를 검사했다. 보행 범위 안의 인접 모서리와 표지 기둥까지 접근·복귀를 검사했다.

## 청사 계단 앞 보도와 적재함이 달린 이륜차

2026년 6월 네이버 거리뷰 [정문과 차양](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-27.03,-8.97,78,Float)과 [지하 주차장 입구에서 본 계단](https://map.naver.com/p?p=u6zfkYrh6T4Q8Hoxz_aNew,-30.01,-13.77,78,Float)을 대조했다. 주차선 바로 옆의 밝은 경계, 첫 단 앞을 돌아 나오는 노란 블록과 흰색 앞가리개에 붉은 적재함을 단 이륜차가 보인다.

- 지형 경사가 차양 아래 중간부터 급격히 바뀌던 구간을 연장해 완만하게 이었다. 장애인 주차면의 승하차 여유 공간을 유지하고, 포장과 자전거도로를 차양 쪽까지 연장했다. 정문 축이 연석에 대해 비스듬해 첫 단의 방향을 따라 경고블록을 놓았다.
- 정문과 차양 사이에 보이는 이륜차는 전용 적재함 띠와 고무끈, 거울, 받침을 붙인 정지 차량이다. 방문 차량의 소속과 상시 주차 여부는 미확인이다. 다른 배달차와 일반 차량의 차체, 기존 번호판 순서를 유지했다.
- 원본 건물의 벽을 기준으로 계단 첫 단과 차양 기둥 사이를 각각 33곳에서 측정했다. 차양 앞 양 끝의 높이 차이는 약 49cm에서 1.61cm로 줄었다. 첫 단 높이는 15.3~16.6cm, 이륜차의 양쪽 타이어와 포장 높이 차이는 4mm 이내다. 모두 모델 수치다. 실제 바닥의 경사와 블록 개수는 사진을 토대로 추정했다.
- 계단과 차양은 이동 반경 밖이다. 두 바퀴의 접지와 계단·유도선·벤치 앞 간격을 검사하고 반경 안에서 전후 104개 화면을 촬영했다. 보도 모서리의 보행과 닫힌 차단기까지 접근한 뒤 복귀하는 동작을 따로 확인했다.

## 청사 장애인 전용 주차구역

2026년 6월 네이버 거리뷰의 [정면에 가까운 시점](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-46.42,-0.04,45,Float)과 [비껴 본 주차면](https://map.naver.com/p?p=QhbyPdBxF-wIGUlRfTz95w,-14.89,-8.96,53.75,Float)을 대조했다. 왼쪽 주차턱 뒤로 얇은 지주와 청보라색 판이 서 있다. 차가 들어오는 쪽의 흰 선을 가로질러 작은 휠체어 표식이 하나 더 있다.

- 상단의 장애인 전용 주차구역 문구, P와 휠체어 기호를 도형으로 그렸다. 판 하부의 작은 글자는 판독할 수 없어 인쇄 줄의 밝기만 표현했다. 지주 받침과 볼트, 띠쇠 및 테두리는 사진 비례를 참고한 추정이다. 금속 뒷판과 파란 전면이 겹쳐 비스듬히 볼 때 회색으로 보이던 곳은 바깥 테두리만 둘러 해결했다.
- 큰 기호와 작은 표식, 안내판에 같은 도안을 사용했다. 기존 다른 주차장의 청색은 유지하고 이곳만 바랜 색으로 바꾸었다. 작은 표식은 경사에 맞춰 네 모서리 높이를 따로 잡고 자전거길 쪽으로 넘지 않게 했다.
- 이동 한계 밖에 있는 주차면이라 모델의 여유와 반경 안에서 본 모습을 구분했다. 승하차 통로를 따라 5cm 간격으로 97곳에서 반경 49cm를 비웠다. 모델에서 지주 받침과 표시판이 뒤 난간을 침범하지 않으며 수평 여유는 최소 24.8cm다. 차량과 주차턱은 기존 위치를 유지했다.

## 아이프라자와 리더스프라자 사이의 보수 흔적과 주차 표시기

네이버 거리뷰의 [2026년 6월 양쪽 차고](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-1,-15.31,47,Float)와 [2024년 12월 같은 자리](https://map.naver.com/p?p=OQbkjnTCsjIzoiAcXq2a9Q,0,-10,38,Float)를 다시 대조했다. [표시기 확대](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-3,-13,25,Float)에서 오른쪽 차고의 왼쪽 기둥 앞에 검은 표시기, 황색 받침, 위쪽 붉은 경광등이 확인된다. [연석 쪽을 내려다본 화면](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-3.04,-24.11,25,Float)에는 둥근 덮개 주위로 닳은 회색 블록, 가장자리의 황색 흔적과 배수구 쪽으로 비스듬히 갈라진 콘크리트가 보인다.

- 주차가능대수 표시기는 리더스프라자 쪽 차고의 진입 폭 밖에 두었다. 검은 기둥과 상단 반사 띠, 받침 고정쇠와 경광등, 전면의 문구와 녹색 점을 표현했다. 차고 내부의 실제 잔여 면수와 연동하지 않으며 사진에 보인 순간 숫자는 옮기지 않았다. 옆의 흰 배선과 배관은 기존 B 제작분이다.
- 두 덮개의 크기와 중심을 유지하면서 둘레의 마모, 수거함 곁의 덧댄 바닥과 부분적인 검은 틈, 연석을 따라 난 이음매와 갈라진 포장을 더했다. 근접 비교 뒤 타일 간 명도 차와 줄눈을 줄였다. 소재와 균열 폭은 사진에 비례해 추정했다. 계절에 따라 달라진 종이 상자와 포대는 상설 물체로 넣지 않았다.
- 이동 검사에서 차고 경계까지 표시기 본체와 받침의 최소 평면 여유는 19.25cm였다. 기둥 옆 골목의 세 경로를 720걸음 왕복하고 두 차고에 걸친 기존 2,160걸음과 1009번 주변 9회전을 검사했다. 기둥 뒤의 실제 주차장 내부는 측정 범위에서 제외했다.

## 발에 밀리는 쓰레기와 청소 도구

네이버 거리뷰 [2026년 6월 수거함 앞](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-3,-13,25,Float)과 [2024년 12월 같은 골목](https://map.naver.com/p?p=OQbkjnTCsjIzoiAcXq2a9Q,0,-10,38,Float)에서 흰 포대와 상자의 수와 위치가 다르다. [길 건너 두 차고](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,163,-7,51,Float)와 [동탄중심상가2길 16번 쪽](https://map.naver.com/p?p=SihS3m01TIJ0xXZvAf878A,-128,-8,58,Float)도 대조했다. 차고 옆 붉은 봉투와 빗자루, 상가 사이 검은 봉투를 포함했다. 실제 사진에 없는 병과 컵을 포함해 배치와 크기는 장면을 위한 추정이다. 쓰레기 수량이나 특정 점포의 관리 상태를 보여 주는 자료로 쓸 수 없다.

- [배치와 반응](../../src/mobility/loose.cpp)은 포대·포장 상자·페트병·일회용 컵·음료 캔·종잇조각·골판지·빗자루를 구별한다. 북쪽 상가의 관찰 지점 외에는 독립적인 난수 시드와 보행면 판정으로 길 가장자리에 소량씩 배치한다. 고정 수거함과 설치물은 기존 충돌체를 유지한다. 물건이 이동한 위치는 실행 중에만 유지한다.
- 실제 플레이어가 이동한 선분을 초당 약 120회로 나눠 발과 물건의 접촉을 구한다. 포대는 걸어서 밀면 미끄러지고 달려 부딪히면 쓰러진다. 병이나 컵은 넘어지고 캔은 옆으로 구른다. 빗자루는 끝에 걸리면 회전한다. 주변 물건에도 충격을 전달한다. 작은 물건은 보행을 막지 않는다. 차량이나 NPC가 쓰레기를 밀거나 수거하는 동작은 지원하지 않는다.
- 지면과 포장 높이가 다른 구간을 위해 초기 위치 주변에서 수평에 가까운 면을 모아 둔다. 이동할 때만 그 면의 높이를 보간하고 멀리 밀려나 저장 범위를 벗어나면 기본 지형 높이를 쓴다. [외형](../../src/mobility/loose_mesh.cpp)은 동적 보행자 버퍼를 함께 사용하며 작은 물품은 15m, 큰 물품은 28m 안에서 그린다. 물리 반응은 경량 근사이고 내용물의 변형이나 액체는 모사하지 않는다.
- [검사](../../qa/mobility/loose.hpp)는 `qa\mobility\check.cmd`에서 실행한다. 빌드 후 `build\mobility.exe --loose`로 단독 재현할 수 있다. 걷기·달리기, 기울기와 회전, 마찰 정지, 시간 건너뛰기, 상자가 캔을 밀어내는 경우, 실제 지형에서의 보행을 검사한다.

## 아이프라자 출차 경고와 리더스프라자 차단봉

네이버 거리뷰 [2026년 6월 아이프라자](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-38,-7.14,45,Float)와 [두 차고 사이](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,-28.57,-4.02,45,Float), [리더스프라자](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,14,-1.19,45,Float)를 [2024년 12월 같은 출입구](https://map.naver.com/p?p=OQbkjnTCsjIzoiAcXq2a9Q,18.65,-6.3,38,Float)와 대조했다.

- [입구 설비](../../src/mobility/courts.cpp)는 각 차고를 지나는 도로 축과 외벽 방향을 따로 쓴다. 아이프라자 왼쪽 기둥의 두 면에 보이는 흰 글씨와 붉은 경광등, 배수로 뒤 검정·노랑 보호턱을 반영했다. 글자는 판독이 어려워 ‘출차주의’로 추정했다.
- 리더스프라자에는 안쪽 붉은 막대 하나와 오른쪽 벽의 흰 조명 두 개가 보인다. 조명이 달린 높이와 차단기 위치, 실제 진입 경사와 바닥의 마모는 추정이다. 사진에서 보이는 입구까지만 묘사했다. 이 두 곳의 지하층 주행과 차단기 개폐는 지원하지 않는다.
- [통행 검사](../../qa/mobility/northshops.hpp)는 증설한 경고판의 충돌과 이탈을 확인하고, 두 차고 가운데를 가로질러 기존 분리대의 수거함과 주차 표시대를 돌아 걷는다. 기존 직선 횡단 및 분리대 통행 검사도 함께 수행한다.

## 리더스프라자 차고와 기가막회 앞 낮은 단

네이버 거리뷰 [2026년 6월 진입부](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,25,-8,44,Float)와 [2024년 12월 정면](https://map.naver.com/p?p=OQbkjnTCsjIzoiAcXq2a9Q,52,-7,39,Float), [같은 시기 보도 쪽](https://map.naver.com/p?p=OQbkjnTCsjIzoiAcXq2a9Q,43.71,-17.64,39,Float)을 대조했다.

- 두 촬영 시기에 확인되는 노랑·검정 보호대와 진열대 밑 갈색 단을 [차고 진입로](../../src/mobility/courts.cpp)에 연결했다. 기존 B 기둥판 앞에 둔 보호대는 둥근 모서리와 가운데 가로대, 바닥 체결부가 있고 통과할 수 없다. [단의 높이](../../src/mobility/leaders_landing.hpp)는 보도와 맞닿는 부분에서 약 6cm로 추정하고 문과 차고 방향으로 낮췄다. 통합본의 플레이어 시점은 단차를 발 길이 정도에 나누어 오른다. 실제 재료와 치수는 확인되지 않았다.
- 겨울의 갈색 상자 두 개와 밝은 포장물을 참고했다. 여름 사진의 파란 운반 상자와 B의 기존 시설은 중복 생성하지 않았다. 계절이나 시간대에 따라 물건을 교체하지 않는다. 재질·중량과 상자의 개폐 상태, 포장재가 흩어지는 동작은 추정이다. 점포의 관리 상태나 쓰레기 여부는 판단하지 않았다.
- [물건의 움직임](../../src/mobility/loose.cpp)은 물건끼리 밀어낼 때도 이동한 위치에서 받치는 면을 갱신한다. 열린 골판지 상자가 빠르게 밀릴 때 안에 있던 [구겨진 포장재](../../src/mobility/loose_mesh.cpp)가 한 번만 분리된다. 다시 건드리면 포장재만 따로 움직일 수 있다.
- [보행·접촉 검사](../../qa/mobility/loose.hpp)는 주차장과 점포 접근 768걸음, 보호대 접촉·후퇴와 30·60·120Hz에서 걷기·달리기 18건을 확인한다. 대각선으로 지나가면 가까운 상자가 단 아래로 떨어지고 옆 상자는 진열대 쪽으로 옮겨진다. 두 상자를 각각 정면으로 밀어 보도에 내려가는지도 검사한다.

## 씨티플러스 주차장과 보도 사이

[2026년 6월 옆모습](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,36,-2,50,Float), [같은 날 바닥](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,50.67,-14.12,47.19,Float), [2024년 12월 정면](https://map.naver.com/p?p=cUQKrHCwvnGa7D1dkJLzMQ,8.97,-4.12,47.19,Float)을 네이버 지도 거리뷰에서 확인했다. 입구 위 노란 글씨가 겨울 사진에서 가장 뚜렷하다.

- [씨티플러스 진입부](../../src/mobility/city_entry.hpp)의 반사경을 차도 쪽으로 약 2.27m 옮겼다. 도로에서는 은색 뒷판과 주황색 지주, 안쪽에서는 둥근 앞면이 보인다. 렌즈는 곡률에 따라 빛이 달라지는 재질이다. 실시간 후방 영상을 출력하지 않는다. 지주와 테두리 모두 보행 충돌에 포함했다.
- 차단봉의 위치와 충돌 범위는 유지했다. 왼쪽 제어함, 한 줄의 붉은 표시등과 상부 주차장 이름, 내려가는 쪽의 어두운 벽, 양쪽 보호턱, 배수로 다음의 낮은 과속방지턱을 만들었다. 수거함 뒤의 경사로 옹벽에 화단과 두 줄의 보호관을 연결했다. 경광등 밑 세로 문구와 치수, 가려진 부분은 추정했다. 차단봉은 닫혀 있고 내부 주차 동선은 구현하지 않았다.
- [B의 수거함과 배관](../places/LEADERS-ROW-1221.md)은 그대로 두었다. 수거함 근처의 종이, 주차면 옆 병과 전단은 보행 반응을 위한 가상 물건이다. 실제 점포의 쓰레기 배출이나 소유 관계를 뜻하지 않는다.
- [밀기와 보행 검사](../../qa/mobility/loose.hpp)는 30·60·120Hz에서 걷기와 달리기로 종이를 밀고 되돌아간다. 기둥과의 거리, 종이의 움직임과 정지를 확인한다. 경사진 연석에 평행한 위치와 차단봉 사이의 거리는 좌우가 다르므로 차단봉 양 끝을 잇는 선분 기준으로 플레이어의 정지 위치를 검사한다.

## 씨티플러스 첫 점포의 발판과 노상 주차기둥

[2026년 6월 입구](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,60.89,-15.17,47,Float), [같은 날 주차면](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,109.37,-18.92,47,Float), [2024년 12월 보도](https://map.naver.com/p?p=cUQKrHCwvnGa7D1dkJLzMQ,61.22,-25.34,45,Float)를 네이버 지도 거리뷰로 대조했다.

- 두 시기에 진입로와 점포 사이에서 보이는 목재 덮개, 앞쪽의 열린 틈과 가로 받침, 떨어져 있는 긴 판을 [보도](../../src/mobility/courts.cpp)에 반영했다. 점자블록은 발판 직전에서 끝난다. 여름 사진에 보이는 검정·노랑 보호대는 첫 번째 파란 주차기둥의 도로 쪽으로 옮겼다. 보호대와 본체의 충돌 영역을 나눴다.
- [보행 높이](../../src/mobility/city_deck.hpp)는 발판에서 지면 위 8.6cm, 앞쪽 얇은 판에서 5.3cm로 추정했다. B의 출입문과 고무 매트는 보존했다. 노출된 틈은 목재 밑 그늘로 처리했다. 배수관 연결 여부와 실제 깊이는 확인하지 못했다.
- 기존 전단지 한 장을 보도에서 발판으로 옮겼다. 상호와 관련 없는 게임용 소품이다. 긴 판을 64cm 이하 구간으로 나눠, 바닥이 완만하게 굽는 곳에서도 발판 높이가 소품 배치 허용 범위를 넘어가지 않도록 했다. 처음에는 한 장으로 그린 발판이 가운데에서 약 4mm 떠서 전단지가 사라졌다.
- [보행과 물건 검사](../../qa/mobility/loose.hpp)는 일곱 경로를 양방향으로 걸으며 높이와 충돌을 기록한다. 30·60·120Hz의 걷기와 달리기로 종이를 밀어 단차를 내려가고 멈추는지, 도로에서는 보호대 앞에서 멈췄다가 돌아 나올 수 있는지 확인한다.

## 씨티플러스 공용 현관 앞의 주차기기와 보호 난간

[2026년 6월 보도와 차량 사이](https://map.naver.com/p?p=q-Vci1u5zH7OVklbCQSp-Q,54,-6,77,Float), [2024년 12월 두 난간의 위치](https://map.naver.com/p?p=xc-m4phYfhIPmmKES9C7xg,25.58,-15.75,77,Float), [같은 날 오른쪽 기기](https://map.naver.com/p?p=xc-m4phYfhIPmmKES9C7xg,64.4,-8.97,77,Float)를 네이버 지도 거리뷰로 대조했다.

- [주차면](../../src/mobility/northshops.cpp)에 빠진 파란 기기 하나를 보완해 세 대로 맞췄다. 첫 기기는 낮은 검정·노랑 보호대만 유지하고, 나머지 두 기기는 보도 쪽 뒷면과 양옆에 은색 난간을 추가했다. 기기 앞면의 둥근 부분과 짧은 홈, 표시부, 바닥의 고정판과 부식된 고정 고리를 구분했다. 기기 내부 기능과 안내 문구는 확인하지 못했다. 기기 간격은 지도 주차면에 맞췄고 높이, 관 지름, 고정 방식 및 차량에 가려진 부분은 추정했다.
- [보행 검사](../../qa/mobility/northshops.hpp)는 기기와 낮은 보호대 세 쌍, 난간 두 개의 양 끝과 뒷면 중앙에서 충돌을 확인한다. 난간 양쪽에서 보도 안팎 두 경로로 접근해 방향을 돌리며 걷고 달린다. [물건 밀기 검사](../../qa/mobility/loose.hpp)는 봉투와 병, 긴 빗자루를 뒤쪽 난간으로 밀었다가 물러선다. 30·60·120Hz, 걷기·달리기 조합마다 몸체 전체가 통과하지 않고 멈추는지 확인한다. 검사에 넣은 물건은 현장에 상시 배치하지 않는다.
- 여름에는 흰 벽 앞 여러 색 플라스틱 상자와 낮은 발판, 겨울에는 상자 위의 포장물과 다른 위치의 집기가 보인다. 계절별 수량을 합산하지 않았다. 점포 유리, 공용 현관, 적치물은 이 변경에서 다루지 않았다.

## 씨티플러스 적치대와 이동한 물건의 바닥 접촉

[네이버 거리뷰 2026년 6월](https://map.naver.com/p?p=q-Vci1u5zH7OVklbCQSp-Q,54,-6,77,Float)에는 공용문 옆 낮은 받침 위에 남색·파란색·녹색·주황색 음료 상자가 보인다. [2024년 12월](https://map.naver.com/p?p=xc-m4phYfhIPmmKES9C7xg,64.4,-8.97,77,Float)에는 상자의 위치와 그 위의 포장물이 다르다. 여름 배치를 택했다. 차와 나무에 가린 단수, 색의 순서, 받침 높이와 재질은 추정했다. 벽과 창, 공용문은 B 담당이다.

- [받침](../../src/mobility/courts.cpp)은 공용문 매트 앞에서 끝나는 석재 여섯 장으로 만들고 앞 모서리의 색 차이와 마모를 표현했다. 71mm 높이를 걸음에 맞춰 완만하게 연결했다.
- [빈 상자](../../src/mobility/loose_mesh.cpp) 15개를 4·3·4·4단으로 놓고 손잡이, 테두리, 내부 칸막이를 구분했다. 발에 닿으면 한 줄씩 밀린다. [물리 처리](../../src/mobility/loose.cpp)는 이동과 회전 전에 두 상자 테두리를 네 방향에 투영해 겹침을 검사한다. 줄 안에서 낱개로 무너지지는 않는다.
- 물건이 처음 놓인 범위를 벗어나도 낮은 포장·점자블록·배수구의 높이를 조회할 수 있게 했다. 긴 빗자루는 중심과 양쪽 6곳을 회전할 때도 확인한다. 바닥의 모든 장식이나 높은 단차를 저장하지 않는다.
- [회귀 검사](../../qa/mobility/loose.hpp)는 보행 800구간과 4개 줄, 세 방향, 두 속도, 30·60·120Hz 조합 72회에서 이동량·정지·들뜸·겹침을 확인한다. 주차기기 뒤쪽 점자블록은 빗자루 중심과 한쪽 끝만 걸친 자세를 구분해 검사한다.

## 로하스애비뉴 차고 옆의 청소 물건

[2026년 6월 네이버 거리뷰](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,155,-17,18,Float)와 [2024년 12월 같은 구간](https://map.naver.com/p?p=OQbkjnTCsjIzoiAcXq2a9Q,162.5,-9.6,12,Float)을 [B의 양쪽 차고 대조 기록](https://github.com/wooch123/dongtan/blob/0673e97/docs/places/NORTH-CONNECTIONS-1221.md)과 비교했다. 기둥 사이 실제 간격은 원본 지도의 건물 사이보다 좁아 보인다. 왼쪽 건물 외벽과 네 연결구를 기준으로 위치를 맞췄다.

- [포대와 빗자루](../../src/mobility/loose.cpp)를 93번 앞에서 약 9m 옮겼다. 여름 사진의 자주색 포대와 노란 솔을 택했다. 회색 통의 고정 여부는 확인하지 못했고 겨울에만 보인 상자와 파란 포장물은 추가하지 않았다.
- [빗자루](../../src/mobility/loose_mesh.cpp)에 손잡이 아래의 고리, 벗겨진 칠과 벌어진 솔을 더했다. [관 아래 보도](../../src/mobility/courts.cpp)에는 이어 붙인 콘크리트와 닳은 앞줄, 오른쪽 경계석을 표현했다. 판의 분할과 경계석 높이는 추정했다. 건물 외곽과 차로 폭은 유지했다.
- [밀기 검사](../../qa/mobility/loose.hpp)는 포대에 열 방향, 빗자루에 한 방향으로 접근해 걷거나 달린 뒤 물러서는 동작을 30·60·120Hz로 반복한다. 벽에 부딪혀 기울었다가 서는 경우와 열린 쪽으로 넘어지는 경우를 따로 확인한다.

## 그린프라자와 씨엘호텔 쪽 차고 사이의 수거함

[네이버 거리뷰 2026년 6월](https://map.naver.com/p?p=SihS3m01TIJ0xXZvAf878A,-112,-10,11,Float)에서 확인한 주황 뚜껑 수거함 세 개를 선택했다. [2024년 12월 옆 각도](https://map.naver.com/p?p=D29c2lhZaHJE18YKqOLivQ,-111,-7,21,Float)에는 더 많은 뚜껑이 보이지만, 가려진 물체까지 합산하지 않았다. [B의 시점별 대조](https://github.com/wooch123/dongtan/blob/a922323/docs/places/PASSAGE-PIERS-1221.md)를 함께 확인했다.

- [차고의 양쪽 기둥](../../src/mobility/loose.cpp)을 각각 기준으로 78번 쪽에 두 통, 80번 쪽에 한 통을 놓았다. 실제 두 입구보다 원본 지도의 앞뒤 간격이 커 한 줄로 붙여 두지 않았다. 기존 검은 봉투와 접힌 판재를 유지했다. [낮은 쪽의 포장](../../src/mobility/courts.cpp)은 밝게 보수한 자국과 앞줄의 어두운 이음새를 반영했다. 판의 수와 단차, 수거함의 크기와 무게는 추정이다.
- [수거함](../../src/mobility/loose_mesh.cpp)에 사선으로 기울어진 뚜껑 가장자리와 닳은 표시, 뒤쪽 손잡이와 경첩, 앞발, 고무 바퀴와 축을 만들었다. 글자와 개별 식별 번호를 복제하지 않았다. 뚜껑은 닫힌 상태다. 플레이어가 밀면 통 전체가 움직이며, 바퀴는 실제 이동 중 축에 수직인 성분만큼 회전한다. 옆으로 밀면 앞발이 끌려 더 빨리 감속한다. 보행자의 통과를 가로막지 않는다.
- [반응 검사](../../qa/mobility/loose.hpp)는 통마다 앞과 양옆 세 방향, 걷기와 달리기, 30·60·120Hz를 조합해 54회 밀고 물러난다. 초기 물건 간격, 이동 중 위치와 정지, 주변 봉투·판재·컵과의 접촉, 고정물 관통을 확인한다. 두 차고에서 동일한 초기 속도를 앞과 옆으로 가한 12회 검사는 이동 거리와 회전각을 비교한다.

## 두 차고의 문턱과 배수판

[78번 앞에서 본 2026년 6월 거리뷰](https://map.naver.com/p?p=SihS3m01TIJ0xXZvAf878A,-116,-16,40,Float)와 [2024년 12월 같은 방향](https://map.naver.com/p?p=D29c2lhZaHJE18YKqOLivQ,-116,-16,40,Float)에서 밝은 문턱과 검은 가로 배수판을 대조했다. [80번 쪽에서 본 2026년 6월 거리뷰](https://map.naver.com/p?p=qi4v6u3xTTeiMlz9WrgLLQ,153,-13,36,Float)에서는 붉은 포장 끝의 원형 무늬와 차도 쪽 빗물받이를 확인했다.

- [진입부](../../src/mobility/courts.cpp)의 가까운 거리에서만 콘크리트 원형 무늬를 그리고 차륜 경로에서 홈의 폭과 명암을 줄인다. 78번은 무늬 뒤로 검은 배수판을 가로지르게 하고 오른쪽 금속을 밝게 처리했다. 배수판 뒤쪽에는 밝은 벽돌을 남겼다. 80번은 기존 붉은 포장의 끝에서 밝은 문턱으로 이어진다.
- 입구 폭과 깊이, 보도 높이, 충돌 경계는 유지했다. 무늬의 지름·열 수, 닳은 정도와 배수살 수는 보이는 비율을 바탕으로 한 표현이다. 사진에서 보이지 않는 차고 내부는 추정하지 않았다.
- [진입부 검사](../../qa/mobility/northshops.hpp)에서 양쪽의 원형 무늬와 78번의 가로 배수살 높이, 물체별 상세 단계, 문턱 세 경로의 양방향 이동 504회를 확인한다.

## 수거함과 봉투의 연속 접촉

78번의 수거함을 첫 동작 뒤에 비스듬히 한 번 더 밀어 보니, 두 통과 봉투가 연이어 부딪힐 때 정지한 봉투가 앞서 처리한 통으로 밀려 들어갔다. [접촉 계산](../../src/mobility/loose.cpp)은 속도 변화 없이 위치가 바뀐 물체도 다음 검사에 참여시킨다. 한 번의 계산에서 충격은 첫 순회에만 가한다. 위치 조정은 첫 순회를 포함해 최대 다섯 번으로 제한하고 떨어지면 즉시 종료한다.

[반복 밀기 검사](../../qa/mobility/loose.hpp)는 통 세 개마다 15도 간격의 24방향에서 출발한다. 고정물과 겹친 시작점은 별도로 세고, 나머지는 두 보행 속도와 세 갱신 주기로 시험한다. A48과 B27을 합친 판에서 354조건 중 27조건이 겹쳤고 가장 깊은 겹침은 10.86mm였다. 수정한 시험본은 354조건 모두 7초 안에 정지했고 접촉 모형 간 여유가 최소 0.70mm였다. 수거함의 충돌 범위는 모서리를 감싸는 원으로 근사한다.

## 북측 85 차고 옆 회색 바퀴통

[네이버 거리뷰 동쪽](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,-94,-9.75,12.2,Float)과
[남향](https://map.naver.com/p?p=YS5mz027RySG685UCSc1Vw,155,-17,18,Float)의
2026년 6월 장면에서 소방 연결구 왼편 포대 뒤의 진회색 통과 밝은 상단 테두리, 하단의 검은 바퀴를 대조했다.
[겨울 장면](https://map.naver.com/p?p=OQbkjnTCsjIzoiAcXq2a9Q,155,-17,18,Float)의
상자와 파란 포장물은 계절이 달라 추가하지 않았다. 바퀴통은 A에서만 생성한다.
규격과 발 위치는 추정이며 글자나 문양은 넣지 않았다. 옆면의 쓸린 자국과 뒷축을 표현했다.

기울기와 회전 방향을 고려해 뒷바퀴 두 점과 앞 받침 두 점에서 지지 높이를 찾는다.
세 점포 앞의 기존 바퀴통에도 같은 방식으로 적용한다. 원본 통합 지도에서 바퀴통, 빗자루, 포대에
각각 12방향으로 접근했다. 벽이나 설비로 막힌 시작점 11곳을 제외하고 걷기와 달리기, 30·60·120Hz로
150회를 검사했다. 플레이어 통과, 바퀴 회전, 접지와 정지 여부, 다른 물건 및 고정물과의 간격을 확인한다.

## 로하스애비뉴 소방 연결구 앞 보수면

같은 6월 거리뷰에서 차고 안쪽 소방 연결구 앞에 점이 남은 포장 두 줄과 색이 다른 보수면, 포대를 거쳐 빗자루 아래로 이어지는 이음매가 보인다. 원래의 차도 건너편 유도선은 유지했다. 두 줄의 시작을 한 장 차이로 두고 회색 이음재와 마모를 표현했다. 30cm 모듈과 장수는 화면에서 추정했다. 포장 꼭짓점의 진입 폭 이격 및 접지 높이, 가로 방향 보행 세 줄을 왕복 검사한다.

## 로하스애비뉴 짧은 경계석과 보행 여유

6월과 겨울 모두 오른쪽 소화전 옆의 돌출 경계석에서 어두운 옆면과 밝은 윗면을 확인했다. 높은 부분은 지면 기준 21.8cm, 길이 약 1.05m로 추정해 경사와 함께 세우고 발치의 짧은 이음돌은 낮게 두었다. 경계석의 입체 부분에만 충돌선을 적용했다.

첫 시도에서 돌출부를 1.578m까지 두자 벽에서 1.66m인 횡단선의 검사 34건이 막혔다. 돌출부 끝을 1.335m로 조정한 뒤 기존 두 차고의 1,952개 통행 표본 모두 통과했다. A 검사에는 옆면 12곳의 충돌과 바깥 통행, 끝으로 걸었을 때의 정지 위치를 추가했다.

## 로하스애비뉴와 아인슈타인 타워 출차 경고함 간섭

B29 [출차 경고판](../places/NORTH-ALERT-1221.md)의 두 기둥에 붙은 함은 벽보다 튀어나온다. 바퀴통과 포대, 빗자루를 미는 150회 중 84회에서 보수적으로 계산한 뚜껑과 경고함의 평면 범위가 겹쳤다. 두 표지의 폭과 앞면 글자를 포함한 경계에 29cm 폭의 충돌 영역을 두고 85번 통은 벽에서 14.7cm 더 떨어뜨렸다. 경고함 외형과 위치를 바꿀 때는 A의 주차장 충돌선과 함께 검토한다.

보행자의 시작점 36개 중 고정물과 겹치는 12개를 제외했다. 나머지 24개에서 30·60·120Hz, 두 속도로 총 144회 다시 밀었다. 뚜껑과 경고함의 두 축씩을 사용해 매 프레임 분리 여부를 검사했다. 평면 기준 최소 분리 간격은 약 19.5mm였다. 66회에서 회색 통이 7cm 이상 움직였고 모든 검사에서 세 물건이 멈췄다.

## 씨티플러스 103 · 현관 오른쪽으로 옮긴 상자

[네이버 거리뷰 여름 정면](https://map.naver.com/p?p=q-Vci1u5zH7OVklbCQSp-Q,53,-4,33,Float)과 [주차면 쪽](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,60.89,-15.17,47,Float), [겨울](https://map.naver.com/p?p=xc-m4phYfhIPmmKES9C7xg,25.58,-15.75,77,Float)을 대조했다. 유리 공용문에서 오른쪽으로 흰 벽, 상자, 작은 수령창이 이어진다. 기존에는 상자가 공용문 왼쪽의 점검문 앞에 있었다. 여름 기준으로 낮은 파란 열을 앞에 두고 네 열과 받침을 공용문 오른쪽으로 옮겼다. 가림이 있어 개수와 간격은 추정했다. 기존 15개 구성을 유지했고 각 열이 한 단위로 밀린다.

공용문 중심과 폭은 유지하고 발판 높이를 계산할 범위를 새 위치까지 늘렸다. 수령창 폭과 위치는 B31이 조정할 예정이므로 그 전에는 수령창 일부가 상자 바로 위에 보인다. 변경 전 보행선과 변경 후 네 선을 함께 확인하고 30·60·120Hz에서 두 속도와 세 방향으로 네 열을 밀었다. 1,440개 보행 표본과 72회 밀기에서 오류가 없었다.

## 씨티플러스 103 · 수령창 아래 나무 발판과 소형 택배 상자

같은 [여름 정면](https://map.naver.com/p?p=q-Vci1u5zH7OVklbCQSp-Q,53,-4,33,Float)과 [비스듬한 각도](https://map.naver.com/p?p=F7YWXuTPoY0ElpsV2joGUQ,60.89,-15.17,47,Float)에서 판재의 긴 방향과 운반 상자 왼쪽 아래의 작은 갈색 상자를 확인했다. 판재는 건물에서 길 쪽으로 뻗도록 돌리고 빛바랜 회갈색, 나사 자국과 닳은 끝을 넣었다. 판 수와 마모, 택배 상자의 치수와 밀림은 추정했다. 겨울과 여름의 적치물을 겹쳐 두지 않았다.

발판 끝에서 작은 상자가 밀려 내려갈 수 있다. 네 열과 작은 상자를 향해 30·60·120Hz에서 두 속도로 걸어갔다가 물러나며 180회 검사했다. 119회에서 상자가 8cm 이상 이동했고 최대 이동은 1.68m, 높이 차는 5.9cm였다. 상자끼리의 원형 충돌 경계 최소 간격은 약 0.76mm였다. 보행자 위치와 물건의 받침 높이, 밀고 난 뒤의 정지도 함께 확인했다.

## 그린프라자 78 · 씨엘호텔 80 출차 경고함과 바퀴통

네이버 거리뷰 [낮은 입구](https://map.naver.com/p?p=SihS3m01TIJ0xXZvAf878A,-116,-16,40,Float)와 [높은 입구](https://map.naver.com/p?p=qi4v6u3xTTeiMlz9WrgLLQ,153,-13,36,Float)에서 본 6월의 주황 뚜껑 세 개를 유지했다. B30의 경고함은 기둥에서 서로 다른 깊이로 튀어나온다. 기둥만으로 막으면 반복해서 미는 동안 뚜껑과 함의 평면 범위가 두 곳 모두 겹쳤다.

지형을 따라 기운 수거함의 윗테, 뒤 경첩과 앞 손잡이를 따로 투영했다. 양쪽 경고함 주위로 22mm 여유를 더했다. 기둥 가까운 통은 각각 11cm와 15.1cm 앞으로 빼고 봉투와의 간격을 확보했다. 거리와 여유는 시뮬레이션 값이다.

원본 지도의 B29 건물에 A56 충돌선을 적용한 사전 검사에서 정면·옆 밀기 54회와 5도 간격 두 번 밀기 1,068회를 통과했다. 시작 위치 38개는 고정물 등으로 서지 못해 제외했다. 경고함과 가장 가까운 간격은 18.1mm, 다른 물건과는 약 0.35mm였다. 차량 진입 50곳과 보행 경로 117곳도 확인했다. B29 단독 건물 검사는 새 경고함 충돌선을 유리나 기둥으로 분류하므로 B30과 함께 다시 검사한다.

## 그린프라자 78 · 수거함 곁의 검은 원판

[네이버 거리뷰 2026년 6월 맞은편](https://map.naver.com/p?p=qi4v6u3xTTeiMlz9WrgLLQ,161,-10,36,Float)에서 주황색 뚜껑 세 개 사이에 손잡이처럼 솟은 부분이 있는 검은 원판이 보인다. 어느 통에 쓰는지와 재질은 확인할 수 없다. 실제 지도에서 두 출구의 거리가 사진보다 길게 보이므로 왼쪽 두 통 옆의 골판지와 가까운 곳에 한 개만 놓았다. 사진에서는 기울어 보이지만 아래에 무엇이 있는지 보이지 않아 초기에는 바닥에 눕혔다.

반지름 약 31cm, 미끄러지는 거리와 무게는 추정했다. 뒤틀린 빛 반사를 줄이도록 둥근 테를 나누고 가까이서 보이는 긁힘, 손잡이와 얕게 솟은 가운데를 만들었다. 발끝이 걸리면 닿은 쪽이 들렸다가 튕긴 뒤 멈춘다. 보도에서 받침 높이는 중앙과 가장자리 여덟 방향을 표본으로 쓴다.

24방향에서 30·60·120Hz로 보행과 달리기를 144회 검사했다. 전부 12cm 이상 밀렸고 138회에서 0.06라디안 이상 기울었다. 가장 크게 기울었을 때 약 11.2도였고 모두 정지했다. 옆 물건과의 원형 충돌선 최소 간격은 0.70mm였다.

## 12월 21일 A58 · 두 차고 입구의 측구와 차선

[78번 진입부](https://map.naver.com/p?p=SihS3m01TIJ0xXZvAf878A,-116,-16,40,Float)와 [80번 진입부](https://map.naver.com/p?p=qi4v6u3xTTeiMlz9WrgLLQ,161,-10,36,Float)의 네이버 거리뷰를 대조했다. 78번은 아스팔트 접합부의 깨진 골재와 어두운 틈이 두드러지고 80번은 옅은 측구와 짧은 철망 주변의 노란 점선이 보인다. 격자 가장자리와 가로살, 모서리 체결부 네 곳과 도막의 끊김을 구분했다. 마모 조각과 볼트 치수는 근사이며 별도 돌출 충돌체를 두지 않았다.

원본 지도에서 각 진입부 576단계씩 걸었다. 인접 표본의 소품 지지면 높이차 최대치는 78번 33.2 mm, 80번 39.3 mm다. 플레이어의 수직 변위와 구분한다. 통합 사본의 북쪽 상가 27,856단계, 통과 5,175회, 오류 0. A 단독 환경의 빌드와 기본 검사, verify는 통과했고 최신 B가 필요한 기존 이동 검사 아홉 그룹은 통합 사본에서 검증했다.

## 12월 21일 A59 · 수거함 사이의 포장재

[6월 그린프라자 쪽](https://map.naver.com/p?p=SihS3m01TIJ0xXZvAf878A,-111,-6,9,Float)과 [씨엘호텔 쪽](https://map.naver.com/p?p=qi4v6u3xTTeiMlz9WrgLLQ,153,-13,12,Float) 네이버 거리뷰 모두에서 수거함 사이의 바닥에 밝은 포장물이 보인다. 재질과 소유는 미확인이다. 바닥에만 주름진 얇은 포장재 한 점을 추가했다. 뜬 높이에 맞춰 접힌 귀가 휘고 내려앉으면 정지한다. 기존 납작한 상자는 근접 시 안감 두 장과 찢긴 골이 보인다. 벽 쪽 높은 폐지 더미와 소화전 옆 받침대의 봉투는 바닥에 중복 배치하지 않았다.

원본 통합 사본에서 13종 308개. 30·60·120 Hz 접근 120회 모두 이동과 들림, 최대 바닥 간격 118.3 mm. 첫 시험의 0.10 mm 겹침을 보정한 뒤 최소 간격 0.70 mm. A 단독에서는 120회가 움직이고 117회 들렸다. 다른 물건에 밀려 먼저 미끄러질 수 있어 직접 차는 6회를 별도로 추가하고 모두 들림·정지를 확인했다. 단독의 기존 건물 연동 검사 실패는 통합 환경에서 재검사한다.

## 12월 21일 A60 · 주황색 수거함의 경첩

A59의 두 네이버 거리뷰에서 보이는 뒷경첩과 앞쪽 손잡이를 기준으로 세 수거함 뚜껑을 몸체와 분리했다. 바퀴 방향으로 갑자기 밀면 손잡이가 들리고 중력으로 돌아와 테두리에 닿을 때 작게 튄다. 뚜껑과 손잡이, 닳은 모서리가 같은 축을 따른다. 회색 덮개는 기존 상태다. 운동 계수와 마모량은 화면 표현을 위한 근사다.

원본 통합 사본의 정면 18회 모두 들렸다가 닫혔고 최대 0.06264 rad였다. 앞쪽 끝 기준 약 33 mm다. 측면을 합쳐 54회, 연속 밀기 1,068회를 확인했다. 기울어진 지면 위의 몸통, 축과 회전하는 손잡이를 경고함에 투영했을 때 최소 간격은 각각 18.1 mm, 43.3 mm였다. 건물 1,035문과 차량 입구 50곳, 기본 검사 및 verify를 통과했다.
