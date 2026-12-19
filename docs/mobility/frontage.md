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

`build\mobility.exe --daeun`은 주차장 내부와 노상주차 열, 표지 기둥 옆 통로, 두 빈 구획의 차체 여유, 동쪽 식재대 양옆 보행을 검사한다. `--frontage`는 원본 지도에서 11곳을 검사한다.
