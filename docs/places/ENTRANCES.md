# 남광장 상가 차량 입구와 보행 입구

2026-12-20에 네이버 지도와 거리뷰, [건물표](../../assets/places/blocks.tsv), 원본 렌더를 대조했다. 아래 번호는 통합 검사에 사용하는 건물 ID다. 주소 대응표나 원본 좌표는 포함하지 않는다. 각 비율은 **해당 직선 외벽 시작점에서 개구부 중심까지**이며 모퉁이 사선은 길이에 넣지 않았다. 폭은 사진의 기둥 간격, 차량과 출입 줄 수, 기존 외벽 구획을 맞춰 A와 합의한 모델값이다. 실측 폭이나 높이가 아니다.

## 동탄문화센터로 남면

[A와 함께 확인한 2026.06 동쪽 사선](https://map.naver.com/p?p=r4Ob7_FxDWuxhoQogFhLJw,-42,-11,65,Float), [2024.12 겨울](https://map.naver.com/p?p=tR8r0IEo_FFzM7fmwfL8aQ,-42,-11,65,Float), [2026.06 맞은편](https://map.naver.com/p?p=YCPqCPywOIw5NKMOXA8EBQ,-13,-9,65,Float)을 비교했다. 개구부 사이 녹지와 기둥을 기준으로 서로 다른 건물임을 구분했다.

| ID | 면과 중심 | 폭 | 확인한 면과 반영 범위 |
|---|---|---:|---|
| 53 제일프라자 | 남면 서→동 87.5% | 5.4m | [26.06 왼쪽 입구](https://map.naver.com/p?p=r4Ob7_FxDWuxhoQogFhLJw,-52,-8,38,Float). 분홍빛 석재, 낮은 인방, 제일프라자, 왼쪽 OUT·오른쪽 IN. 동단의 가상 점포와 유리를 철거하고 북쪽으로 들어가는 두 줄의 입구를 표현했다. |
| 50 아시아프라자 | 남면 서→동 10% | 5.5m | [26.06 오른쪽 입구](https://map.naver.com/p?p=r4Ob7_FxDWuxhoQogFhLJw,-28,-6,37,Float). 자주색 돌기둥과 높은 밝은 천장, 서쪽 안벽 흰 블록. 오른쪽 점포 앞에만 계단이 보인다. 서단 한 칸을 북쪽으로 후퇴시켰다. 차량 방향 표기는 보류했다. |

두 장소 모두 면·순서는 신뢰도 높음, 폭·천장 높이는 중간이다. `bb1c719`에서 50·53과 41의 통로에 겹친 가로수와 보호틀만 빠지게 했다. 나무 중심 외에 보호틀 반대쪽 모서리까지 검사한다. 이 구역의 식재는 별도 화단 없이 나무와 한 쌍의 테두리로 생성되었다.

## 동탄중심상가1길

| ID | 면과 중심 | 폭 | 네이버 거리뷰와 구현 |
|---|---|---:|---|
| 41 두손워터밸리 | 북면 동→서 89% | 5.6m | [26.06 두 입구](https://map.naver.com/p?p=nz-UunQtH03GaTDh7CKGCQ,168,-8,75,Float). 서쪽 끝 노란 내벽과 경고 무늬, 고정 차단기, 건물명과 수직 주차 표기를 유지하면서 기존 균등 분할의 개구부만 남쪽 진입 축에 맞췄다. |
| 47 쎈타프라자 | 북면 동→서 12% | 5.6m | [26.06 서쪽에서](https://map.naver.com/p?p=8u-S9Ju6nFkio0Qgkq-lpQ,144,-9,70,Float) · [24.12](https://map.naver.com/p?p=SetpcoYeSqi1AlzlC5RmFA,168,-8,75,Float). 동단 회색 석재와 어두운 아래, 내부 벽의 주황·검정 띠. 외벽에서 읽힌 ‘센타프라자’와 건물표 이름을 구분했다. 진입금지 안내의 대상과 실제 일방 여부는 미확인. |
| 34 동탄프라자 | 남면 서→동 87% | 3.5m | [26.06 북향](https://map.naver.com/p?p=v36GfNowoWOecoX_vc9riw,9,-12,80,Float) · [26.06 안쪽](https://map.naver.com/p?p=v36GfNowoWOecoX_vc9riw,19,-9,42,Float) · [24.12](https://map.naver.com/p?p=Br-Ygc-PxZ-aLOEjioxSPg,9,-12,80,Float). 동단의 정관장 적색 표기, 오른쪽 파란 안내, 왼쪽 기와 차양을 구분했다. 정관장 표지는 차고 위에만 넣고 매장 문이나 층을 지정하지 않았다. |
| 32 월드프라자 | 남면 서→동 13% | 3.5m | [26.06 정면](https://map.naver.com/p?p=Pd5QBHhBwvsdlbSKY179VA,-13,-6,40,Float) · [24.12](https://map.naver.com/p?p=8oQaypLWAHtdX6erAoUhFw,-13,-6,45,Float). 갈색 석재, 왼쪽 기둥의 적색·청색 패널과 뒤쪽 ‘지하주차장’. 서단 입구 오른쪽에 기존 삼각 박공과 회색 차양을 좁혀 남겼다. |
| 39 동탄반석로 130 | 남면 서→동 72% | 4.35m | [26.06 녹색 매장 옆](https://map.naver.com/p?p=8u-S9Ju6nFkio0Qgkq-lpQ,-32,-3,52,Float) · [26.06 반대편](https://map.naver.com/p?p=irpO2JngPQyT6fSB_0ci7A,16,-10,70,Float) · [24.12](https://map.naver.com/p?p=tMt1209VPtEUk_S1EQ1lhA,15,-4,76,Float). 폭이 넓은 녹색 전면 오른쪽 기둥에 노란 세로 ‘드림프라자’가 있다. 기존 세 칸을 두 구획으로 바꿔 통로의 기둥을 없앴다. 건물표의 미확인 명칭은 유지했다. |

개구부와 표지 위치는 신뢰도 높음, 폭과 안쪽 형상은 중간이다. 41·47은 남쪽, 34·32·39는 북쪽으로 건물 안에 들어간다. 보이지 않는 지하 경사·회전부와 통행 규칙은 추정하지 않았다. 최초 검사에서 32의 회색 차양이 빠지는 오류가 나서 입구 옆 유리면 위에 맞춰 복구한 뒤 전체 검사를 다시 실행했다.


## 동탄문화센터로 동쪽 골목 서면

| ID | 면과 중심 | 폭 | 네이버 거리뷰와 구현 |
|---|---|---:|---|
| 14 돌모루프라자 | 서면 북→남 16% | 5.6m | [26.06 정면](https://map.naver.com/p?p=zXFYfvIwiKv9o0mQt5lywg,86,-9,79,Float) · [북쪽에서](https://map.naver.com/p?p=kx5lSeaEwrvx5Grr-RW_-A,128,-8,77,Float) · [24.12](https://map.naver.com/p?p=F_okNaBCLXy61b2Ge4T5VQ,86,-9,79,Float). 짙은 석재, 호텔벨라 8F, 안쪽 낮은 인방 아래 배관과 왼쪽 OUT·오른쪽 IN. [호텔 공식 안내](https://www.hotelbella.store/)의 8~10층은 안내판에 반영했다. 차량 입구로 호텔 로비 문을 특정하지 않았다. |
| 24 유정프라자 | 서면 북→남 89% | 3.7m | [26.06 남쪽에서](https://map.naver.com/p?p=keS-rhD0bp7IiYW_2xzCtQ,55,-12,77,Float) · [건너편](https://map.naver.com/p?p=0xJJjGGd4Pzq3Zan7gpHRg,108,-9,80,Float) · [북쪽에서](https://map.naver.com/p?p=AnrYMrWBQafCx0VjJMcoQw,128,-10,76,Float) · [24.12](https://map.naver.com/p?p=kWrQkYz8xAkOqynm857R2Q,55,-12,77,Float). HOTEL ICON 아래 한 줄 폭, 안쪽 P 주차장, 연한 기둥과 황흑 표시, 북쪽 유리 위 짧은 녹색 차양. [숙박업 기록](https://db114.kr/place/culture/view/C27_5530000_5770000-201-2009-00002)만으로 현재 영업 층을 확정하지 않았다. |

두 곳은 동쪽으로 들어간다. 개구부 방향·표기 신뢰도 높음, 너비와 안쪽 깊이는 중간이다. 사이의 동서 보행로 포장·말뚝·중앙 식재, 보도 연결과 감속 시설은 A 영역이라 추가하지 않았다. 맞은편 [33번 HIGHVILL 북면](https://map.naver.com/p?p=0xJJjGGd4Pzq3Zan7gpHRg,154.05,6.15,80,Float)의 기둥과 계단이 있는 공용 보행 입구는 차량 입구에서 제외했다.

## 원본과 공개판 회귀 검사

`bb1c719` → `a34ac7e` → `cfb85f6`에서 원본 외벽의 전후 화면과 진입선을 비교했다. 전면 주간과 근접 우천 야간을 함께 확인했다. 39번은 주간 전면만, 41번은 원경이 다른 건물에 가려 입구 근접 화면에서 확인했다.

- 원본 9곳의 나무·보호틀 검사 통과. 기존 차단기가 있는 41은 기존 워터밸리 검사로 유지했다. 나머지 8곳은 외벽 밖 1.1m부터 폭 내 12cm 간격으로 검사해 장애물 0건이었다. 기둥 양옆, 안쪽 3.14m까지 시선과 3.55m 후면 차폐도 검사했다. 진입부의 깊이 3.35m는 시각 표현이다. B에서 기존 외벽 충돌선을 열지 않아 지하로 차를 몰고 들어갈 수는 없다.
- 양쪽 빌드의 `--study`, `--test`, `qa/verify.cmd`와 동일 검증 실행 파일, B 검사, 이동 검사 통과. 공개판에 원본용 입구 0개, 기존 충돌선과 양쪽 지도 출입문 API 동일. 안내판 513/632칸, 기존 504개와 점포 간판 20개 유지, 632번 표시와 633번 거부 확인.
- 6동 재조사 직후 대비 원본 삼각형 6,367,746 → 6,364,678, 배치 1,129 유지, 광원 1,451 → 1,441. 공개판은 삼각형 5,270,470, 배치 1,087, 광원 389로 동일했다. A의 보도 변경과 합본 주행 성능은 별도 검사 대상이다.

## JO프라자와 문화센터로 갈림길

2026-12-20 추가 확인. 서면은 북→남, 차량이 건물에 진입하는 방향은 동쪽으로 읽었다. 표기와 상대 순서 신뢰도 높음, 폭과 비율 중간. 비탈의 실제 구배와 차단기 제어는 다루지 않았다.

| ID · 정면 도로 | 중심 · 폭 | 확인과 구현 |
|---|---|---|
| 7 JO프라자 · 동탄중심상가1길 | 서면 10.5% · 3.7m | [26.06 주차장](https://map.naver.com/p?p=JzB1_AHTy7LGmHK5bLHcXg,80,-6,85,Float) · [옆 상가 포함](https://map.naver.com/p?p=ItmG3HmYPnfMGC5FOvUQeQ,103,-9,83,Float) · [골목과 기둥](https://map.naver.com/p?p=ox7d1gjyXBzWMRwz_kLgbg,96,-6,83,Float). 북단 검은 입구 위에 아래부터 주차장, 호텔애니콜, 7080. 남쪽 밝은 석재 쪽은 불티나 꼬막짬뽕 한 점포로, 유리 두 칸과 짧은 밝은 차양을 두었다. |
| 44 서해더블루 · 동탄문화센터로 | 서면 북쪽 직선 구간 38% · 6.4m | [26.06 차량 입구](https://map.naver.com/p?p=45U5iS41V4JMkR-ixHLX3A,63,-2,83,Float) · [남쪽 유리](https://map.naver.com/p?p=45U5iS41V4JMkR-ixHLX3A,110,-3,80,Float) · [24.12](https://map.naver.com/p?p=-nh_MQ4H8xYYcec2KVcZug,66,-3,75,Float). 왼쪽 적색 OUT, 금색 Parking, 오른쪽 청색 IN. 두 줄과 중앙 설비 자리를 고려했다. 우측 유리와 황동색 틀을 분리하고 기존 주거동을 유지했다. |

7번의 [24.12 사진](https://map.naver.com/p?p=MlzEKIAjX4FwkF7UPXn4Eg,103,-9,80,Float)에는 7080과 차고가 있지만 남쪽 점포가 다르다. 26.06의 한글 띠간판을 [동탄닷컴](https://dongtan.com/stores/44), [사업체 자료](https://www.bizbank.co.kr/article/7632502155-80), 기존 건물표의 1층 107~111호와 대조했다. 각 호의 물리적 경계, 7080 영업 층과 호텔 보행 문은 미확인이다. 안내판을 남측으로 옮겼지만 이 위치가 주출입문이라는 판정은 보류했다.

33번과 44번 사이에는 [26.06 북쪽 사선](https://map.naver.com/p?p=Tzq70R200FhDLmcpdUlzWg,127,-4,50,Float), [남쪽 사선](https://map.naver.com/p?p=45U5iS41V4JMkR-ixHLX3A,41,6,54,Float), [24.12](https://map.naver.com/p?p=9h9xB0PgWE3qp0CFH2UZRg,116,-3,70,Float)에서 별도 길과 HIGHVILL 표기가 보인다. [방문기](https://www.diningcode.com/profile.php?rid=tyOsZwFQAp6B)에도 인접 주차장과 구별하기 어렵다는 기록이 있다. 44번 Parking과 33번 북면 보행 입구를 이 통로와 구분한다. 33번 내부 경사 시작점과 건물 측 개구부는 외부에서 가려져 보류했다.

`a85e801`에서 두 서면 전경과 입구 근접 주간·우천 야간을 비교했다. 초기 비교 도구가 예전 점포표를 써서 새 글씨가 보이지 않았다. 점포표를 검증판과 동일하게 맞추고 해시를 확인한 뒤 5개 문구와 좌우 순서를 다시 확인했다. 양쪽 B·이동·장애물·검증 및 632/633 경계 통과. 원본 1,113문, 공개판 209문 실패 0개, 원본 10개 개구부 앞 장애물 0건, 41번은 고정 차단기 별도 검사. 간판 518/632, 원본 삼각형 6,363,972, 광원 1,438. 공개판 수치와 문 API는 그대로다.

## 동탄중심상가1길 시장 서쪽

2026-12-20 조사. [26.06 북쪽](https://map.naver.com/p?p=U6SgEOjJCu1pnTiD7FKL6g,-4,-7,85,Float)과 [남쪽](https://map.naver.com/p?p=U6SgEOjJCu1pnTiD7FKL6g,177,-6,86,Float)을 기준으로 동서 사선과 겨울을 대조했다. 6·20은 남면 서→동, 10·12는 북면 동→서다. 폭은 외벽의 기둥 사이를 기준으로 한 한 줄 모델값이며 면과 좌우 순서보다 신뢰도가 낮다.

| ID · 구간 | 중심 · 폭 | 관찰 근거와 적용 |
|---|---|---|
| 6 타래프라자 남면 | 87% · 3.9m | [26.06 동단](https://map.naver.com/p?p=h73rn_WaJJBZQsLjiNdH9g,23,-6,63,Float) · [서쪽](https://map.naver.com/p?p=qZY0Tm77TYNK2ZCPcmxRTg,51,-3,84,Float) · [24.12](https://map.naver.com/p?p=UqhIlMgyxV49E-nXSBLqIg,23,-6,63,Float). 검은 타일과 안쪽 밝은 벽, 정기주차, 옆 난간과 계단의 보이는 부분을 반영했다. 계단까지 잡았던 폭을 차로 기준으로 줄였다. 기존 1층 101호 3STAR 한우 표기와 [목재 세로살·아이보리 차양](https://map.naver.com/p?p=h73rn_WaJJBZQsLjiNdH9g,-23,0,61,Float)은 입구 서쪽에 배치했다. |
| 10 프라임빌딩 북면 | 87% · 3.7m | [26.06 서단](https://map.naver.com/p?p=U6SgEOjJCu1pnTiD7FKL6g,148,-8,44,Float) · [24.12](https://map.naver.com/p?p=H_MqDmUQZ-5F5Tm9PbTVQg,177,-6,80,Float). 두 입구 중 왼쪽, 분홍 석재와 청색 COZY HOTEL 8F 및 P를 반영했다. 숙박업 안내 8~9층과 별도다. 동쪽 매장 출입문과 남쪽 로비는 유지했다. |
| 12 광장타워 북면 | 13% · 3.7m | [26.06 동단](https://map.naver.com/p?p=h73rn_WaJJBZQsLjiNdH9g,177,-6,86,Float) · [두 건물 경계](https://map.naver.com/p?p=h73rn_WaJJBZQsLjiNdH9g,132,-6,67,Float) · [24.12](https://map.naver.com/p?p=UqhIlMgyxV49E-nXSBLqIg,159,-6,55,Float). 오른쪽의 낮은 ‘지하주차장’ 금색 표기와 안쪽 황흑 띠, 양쪽 검은 안내판을 반영했다. 신호 등화나 운영 방향을 추정하지 않았다. |
| 20 원영빌딩 남면 | 87% · 3.6m | [26.06 정면](https://map.naver.com/p?p=60rufklh7S9ndurTuaHwaw,15,-6,65,Float) · [사선](https://map.naver.com/p?p=60rufklh7S9ndurTuaHwaw,42,-5,74,Float) · [24.12](https://map.naver.com/p?p=tV9P6-4-a-g_x0AyNiniVg,15,-6,65,Float). 에머이 옆 밝은 기둥과 안벽 녹색 띠가 지하로 이어진다. 안쪽 ‘진입금지’는 관찰된 문구만 반영했다. 출차 전용 여부와 다른 입구는 미확인이다. |

`b2312c4`에서 네 곳의 변경 전후 전경과 개구부 근접 주간·비 오는 야간을 비교했다. 양쪽 지도 숨김 실행·검증·이동 검사 통과. 원본 접근 장애물 0건, 출입문 1,109개, 공개판 209개에 실패 0건이었다. 기존 두 문 API와 504개 글자, 20개 고정 간판 배정 유지. 523/632칸 사용, 633번째 초과 거부. 원본 삼각형 6,360,582, 광원 1,433, 배치 1,129. 기존 외벽 충돌선은 닫힌 상태다.

## 중심 교차로

2026-12-20 조사. 비율은 1번의 안쪽 직선벽, 2·8번의 서쪽 직선벽 안에서 계산했다. 정면의 글씨와 기둥으로 출입 방향을 확인하고 차단기와 옆 점포 폭을 참고해 통과 폭을 추정했다.

| ID · 도로 및 면 | 중심 · 폭 | 관찰과 적용 | 보류 |
|---|---|---|---|
| 1 동탄파라곤Ⅱ · 동탄중심상가1길 남면 안쪽, 서→동 | 50% · 7.2m | [26.06 남동쪽](https://map.naver.com/p?p=JzB1_AHTy7LGmHK5bLHcXg,-36,-4,81,Float) · [같은 달 다른 지점](https://map.naver.com/p?p=kx5lSeaEwrvx5Grr-RW_-A,-39,-3,65,Float). 양옆 벽의 가상 점포를 줄이고 측창·통풍구와 P Parking, 옆 ‘옷 수 선’ 문구를 구분했다. 북쪽으로 들어가는 차고와 앞의 공용 보행로를 분리했다. | 수선점의 호수와 별도 출입구, 경사 시작점 |
| 2 스타프라자 · 메타폴리스로 서면 북→남 | 16% · 6.2m | [25.10](https://map.naver.com/p?p=4k2TR7gChhrLjpIteulEYg,74,-4,68,Float) · [24.12](https://map.naver.com/p?p=FoHA1Ypc3APQOSH9W4YlRg,88,-5,77,Float). 주차장 입구 글씨, 석재와 위쪽 청색 차양을 반영했다. 동쪽으로 향하는 입구의 나무 한 그루를 같은 열 안에서 남쪽으로 옮겨 보호틀까지 비웠다. | 차로별 운영 방향과 하부 설비 |
| 8 신라스테이 동탄 · 메타폴리스로 서면 북→남 | 13% · 5.8m | [25.10](https://map.naver.com/p?p=ghcd-vtm9QSC4mnpJnPPPg,114,-3,62,Float) · [24.12](https://map.naver.com/p?p=mmls0Dq-G-4S6WKhgOAvVg,120,-4,80,Float). 흰 가림판 옆에 있는 동쪽 방향 개구부, 낮은 흰 OUT·PARKING·IN과 검은 띠를 반영했다. | 차량 입구를 호텔 로비나 별도 보행 입구로 지정하지 않았다. |

`34c27fc`에서 전경과 근접 주간·비 오는 야간, 기존 GS25·스타벅스 출입문을 대조했다. 양쪽 숨김 검사 통과. 원본 1,103문, 공개판 209문 실패 0건. 원본 삼각형 6,355,404, 광원 1,425, 배치 1,129, 간판 527/632. 41번 고정 차단기를 제외한 17개 개구부 앞 장애물 0건.

## 동탄중심상가1길 서쪽 끝

2026-12-20 조사. 도로에서 남쪽을 볼 때 17번과 23번 사이의 주차 차단기, 23번의 건물 내부 기계식 주차기, 30번의 두 차로가 서로 다르게 보인다. 건물 경계와 보이는 출입면은 신뢰도가 높다. 다음 수치는 원본 직선벽과 인접 점포·기둥, 차량 대수에 맞춘 A·B 합의값이다.

| ID · 외벽 기준 | 중심 · 폭 | 확인한 표기와 건물 쪽 구현 | 한계 |
|---|---|---|---|
| 17 동탄미래도프라자 · 북면 동→서 | **북서 모서리 밖** 서쪽 2.05m · 3.4m | [26.06 정면](https://map.naver.com/p?p=srhB0me_PBPB6ZfAQPzoWg,171,-7,42,Float) · [24.12](https://map.naver.com/p?p=1EOHM1GCK0YicmuoS7as7Q,172,-7,45,Float). 노란 ‘미래도 프라자 전용주차장’, 흰 차단기와 안쪽 P, 목재·유리·배관과 반대편 벽을 반영했다. 두 건물 사이의 가상 점포·문을 걷어냈다. | 외벽 비율이 1보다 큰 이유는 차가 남쪽으로 내려가는 통로가 건물 **사이**에 있기 때문이다. 고정 차단기 안쪽의 운행과 경사도는 미확인이다. |
| 23 한솔프라자 · 북면 동→서 | 86% · 3.0m | [26.06](https://map.naver.com/p?p=vOC-j1QZEv15fFa5Hz5Www,171,-2,43,Float) · [24.12](https://map.naver.com/p?p=tV9P6-4-a-g_x0AyNiniVg,167,-4,51,Float) · [입점사 안내](https://movieescape.kr/FAQ/). 청색 한솔주차장, 닫힌 금속 셔터와 작은 확인창을 인접 보행 입구와 구분했다. | 기계식 주차기다. 경사로를 추가하지 않았다. 보도 쪽 원형판은 A가 맡는다. |
| 28 엔터프라임빌딩 · 남면 서→동 | 87% · 3.5m | [26.06](https://map.naver.com/p?p=mWCRykysOlk8PhhYl10V1Q,-4,-8,80,Float) · [사선](https://map.naver.com/p?p=CtjxrqOhMuDkC9wX16xiWw,-6,-4,85,Float) · [24.12](https://map.naver.com/p?p=hiUQIGpgK0CZ9gvwmJJ2SQ,-4,-8,80,Float). 북쪽으로 향하는 한 줄 폭의 개구부, 짙은 청색 주차장 간판과 녹색 하부, 노란 측면 판과 유리 테두리를 반영했다. | 옆 점포의 명칭·호수와 경사 시작 위치는 지정하지 않았다. |
| 30 동탄반석로 134 · 북면 긴 구간 동→서 | 20% · 6.4m | [26.06 약국 옆](https://map.naver.com/p?p=CtjxrqOhMuDkC9wX16xiWw,177,-6,80,Float) · [건너편](https://map.naver.com/p?p=mWCRykysOlk8PhhYl10V1Q,163,-4,74,Float) · [24.12](https://map.naver.com/p?p=eqQk1SnKKtVkqBFmbBGlGg,177,-6,80,Float) · [약국 주소](https://heyzip.kr/pharmacy/JDU4MTI3MSM1MSMkMSMkMCMkMDMkNDgxMzUxIzIxIyQxIyQ5IyQ4OSQzNjEyMjIjNjEjJDEjJDQjJDgz). 남쪽으로 들어가는 입구의 왼쪽 OUT·오른쪽 IN, 붉은 양방향 안내와 줄무늬 기둥을 반영했다. | 약국 표기는 동 식별에 사용했다. 위층 영업 층수나 별도 문을 확정하지 않았다. 정산기와 차단기는 A가 맡는다. |

`d4bb221`에서 네 곳 전경과 근접 주간·우천 야간을 비교했다. 양쪽 빌드·숨김 실행·검증, 20회씩 장애물 검사, 이동 검사 통과. 원본 1,095문과 공개판 209문에서 실패 0건. 원본은 22개 접근부 중 17·41번의 고정 차단기를 별도 검사했고 나머지 20곳 앞 장애물은 0건이었다. 간판은 532/632칸, 기존 504개 글자와 나머지 63개 타일은 동일했다. 원본 삼각형 6,349,602, 광원 1,417. 공개판 가상 건물에는 이 입구를 연결하지 않았다.

### 통합 시 확인할 사항

- `ab162b4`는 1·2·30번의 길이 방향 양 끝 0.50m·2.38m, 반경 0.24m인 중앙 정산섬 한 개에만 1mm 허용 오차를 둔다. 모든 표본에서 기존 충돌 검사를 먼저 수행한다. 실제 세 입구에 정산섬만 추가하면 모두 통과하고 그 안에 작은 기둥을 추가하면 세 곳 모두 실패함을 확인했다. 차로별 반경 검사는 A가 맡는다.
- 식재는 R1081 끝 선분에 평행한 C1596·1597의 **현재 연석**에서 보도 쪽으로 배치한다. 1449 끝 횡단부 중심 양옆 6m와 차량 진입 너비, 연석 전환부를 피한다. A의 연석 보정만 로컬에서 재현했을 때 북쪽 1.38m 기준 8·8그루, 1.90m 기준 8·12그루였고 두 경우 모두 횡단·차량 간섭이 없었다. 합본의 다른 설비는 이 수치에 포함되지 않는다.
- `338d1df`는 [26.06 서쪽 접점](https://map.naver.com/p?p=RCa3TzM-WS4ZXV_eN14Piw,-92,-8,80,Float)과 [24.12](https://map.naver.com/p?p=p6T8R5upjkom0XvCqM8Y-Q,-92,-8,80,Float), [A의 카카오 26.09 판독](https://map.kakao.com/?panoid=1214774967&pan=267.4&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW)에 맞춰 도로 안에 있던 동탄반석로 가로수 한 그루를 양 지도에서 제외했다. 횡단 중심은 R1081 종점 13.92m 전이다. 양옆 1.26m와 중앙에서 직교 방향 ±5.45m를 10cm씩 왕복한 654개 표본 중 실패가 각 10건에서 0건으로 줄었다. 나머지 수목의 위치·높이·종류는 동일했다. 앞과 양옆 세 시점 전후 비교 및 양쪽 숨김 실행·검증을 통과했다.

## 메타폴리스로에서 KT삼거리까지

2026-12-20 조사. 네이버 거리뷰의 주차 문구·기둥·가로수 순서를 인접 시점과 겨울 시점에서 대조했다. 면과 구획의 구분은 신뢰도가 높다. 비율과 폭은 외벽에 맞춘 모델값이며 유효 높이·개별 차로 너비·지하 구배는 실측하지 않았다. 차도에서 본 왼쪽이 변의 시작점이다.

| ID · 도로 · 면 시작점 | 중심 · 폭 | 관찰, 적용 및 보류 |
|---|---|---|
| 4 스페스 · 메타폴리스로 동면 pts[1] 남→북 | 78% · 6.6m | [26.06 두 건물](https://map.naver.com/p?p=THZynPZ_BYoAZFxf1Za0BA,-102,-4,112,Float) · [25.10](https://map.naver.com/p?p=4k2TR7gChhrLjpIteulEYg,-59,-4,90,Float) · [A의 카카오 대조](https://map.kakao.com/?panoid=1214774732&pan=270&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW). 검은 Spes Parking 판, 왼쪽 OUT·오른쪽 IN과 인접 유리 로비를 분리했다. 9번과 지하 연결 여부는 미확인이다. |
| 9 트라이엄프 · 메타폴리스로 동면 pts[3] 남→북 | 12.5% · 변 길이의 1/4에서 0.43m 제외 | [26.06](https://map.naver.com/p?p=THZynPZ_BYoAZFxf1Za0BA,-78,-4,68,Float) · [24.12](https://map.naver.com/p?p=FoHA1Ypc3APQOSH9W4YlRg,-90,-5,76,Float). 첫 구획의 두 통로와 중앙 기둥을 포함한 기존 범위다. 기존 차고 형상을 그대로 참조하고 별도 개구부나 상점을 만들지 않았다. |
| 18 센트럴S타운 · 메타폴리스로 동면 pts[3] 남→북 | 16% · 6.8m | [25.10](https://map.naver.com/p?p=QEl6U4FM6AxT6FI_2pzMpg,-93,-4,77,Float) · [24.12](https://map.naver.com/p?p=UXoRmecwh6uII10uIe3F3A,-92,-6,73,Float). 적갈색 돌과 띠를 두른 원기둥, 금색 주차장입구 판을 구현했다. 입구 옆 유리문을 차로로 넓히지 않았다. |
| 15 하이페리온 · 메타폴리스로 남면 pts[2] 서→동 | 69% · 3.8m | [26.08](https://map.naver.com/p?p=Uf_0kghgCdn-MoPA-xhv6w,11,-4,43,Float) · [24.12](https://map.naver.com/p?p=FOIPvnBFH0v1pjIHNuIiMQ,8,-6,76,Float) · [A의 카카오 대조](https://map.kakao.com/?panoid=1214774421&pan=0&zoom=0&map_type=TYPE_MAP&map_attribute=ROADVIEW). 청색 안경점 오른쪽 출구, OUT 표기, 상부 유리와 실외기 격자를 반영했다. |
| 15 하이페리온 · 동탄반석로 서면 pts[1] 북→남 | 9% · 3.8m | [26.06](https://map.naver.com/p?p=0A3Ks_2vobJVpOEYa0FW-g,82,-5,37,Float) · [24.12](https://map.naver.com/p?p=tu86_3-yhmHSPwE5Z71h1Q,93,-6,80,Float). 동물의료센터 쪽 P와 IN을 반영했다. 옆의 붉은 줄이 걸린 창은 통로에서 제외했다. |
| 22 지웰 · 동탄반석로 서면 pts[1] 북→남 | 84% · 7.0m | [26.06](https://map.naver.com/p?p=rah_zyVayUxoD7c_iTVPFg,103,-6,65,Float) · [사선](https://map.naver.com/p?p=NqGf2KBjRwGos4pbR795ZA,83,-4,67,Float) · [24.12](https://map.naver.com/p?p=Qu_y4h6JqeUewTdmuU0J_g,116,-7,69,Float). 안쪽 OUT·IN 판과 중앙 기둥을 반영했다. 기둥을 포함한 총폭이다. |
| 40 센트럴시티 · 동탄지성로 KT삼거리 서면 pts[0] 북→남 | 14% · 7.0m | [26.06](https://map.naver.com/p?p=3yKP8pUFaJ_3zLn4LdDbew,90,-4,69,Float) · [24.12](https://map.naver.com/p?p=mY7PxUx3ZMc3ZFQTLwxzMg,88,-6,73,Float). 가로 줄눈과 건물명, PARKING 아래 개구부를 반영했다. 북쪽 51번 사이의 차단기는 별도다. |

### 보행과 차량 진입부 검사

- `f3c628a`에서 여섯 곳을 추가한 뒤 A의 결합 검사에서 18번 보도 끝과 지지대가 8회 접촉했다. `4c6d83f`에서 나무와 양쪽 지지대를 외벽 진행 방향으로 0.8m 더 이식하고 등주도 0.2m 더 옮겼다. 9번은 같은 방향으로 4.6m 이식했다. 기존 나무와 지지대의 존재, 연석 1593에서 보도 쪽 1.94·2.70·3.44m를 간격 8cm 이하로 양방향 검사한다. 두 곳 모두 실패 0회였고 반경 0.29m를 뺀 최소 여유는 9번 1.93m, 18번 0.35m였다.
- 4번은 B 단독 원본에서 이전 주차 차량과 검사점 21개가 겹쳤다. A가 지정한 차량 한 대의 6.45m 남쪽 이동만 원본 로컬 검사본에 임시 링크했다. 검사 범위와 충돌 조건은 유지했다. A의 차로·보도 및 다른 설비가 모두 결합된 결과는 A에서 별도 확인한다.
- 원본 29개 진입부, 문 1,078개와 공개판 문 209개 검사 통과. 주간·야간 우천 전후 화면을 비교하고 양쪽 숨김 실행, 이동·날씨·충돌, 기존 간판 541개 픽셀과 632칸 상한·633번째 거부를 확인했다. 두 지도의 조명 수는 각각 1,400개와 389개다. 로컬 주소 연결과 상호 배정은 그대로 유지했다.
