# DataMonitor-choisang-0707

반도체 시료 생산주문관리 시스템(SampleOrderSystem) 개인과제 미션1(PoC) 중 "데이터 모니터링 Tool" 항목.

현재 JSON 파일에 저장된 데이터(시료 재고, 주문 상태, 생산 라인) 상태를 콘솔에서 조회·새로고침할 수 있는 관리자 도구를 검증하기 위한 최소 콘솔 애플리케이션이다.

## requirement.md 대비 반영한 모니터링 항목

`docs/requirement.md` 5.5절(모니터링), 5.6절(생산 라인)을 기준으로 다음을 구현했다.

| 요구사항(requirement.md) | 반영 내용 |
|---|---|
| 5.5 주문량 확인: 상태별(RESERVED/CONFIRMED/PRODUCING/RELEASE) 목록 확인 | `[1] 주문 상태별 현황` — 상태별 건수 집계 + 상태별 상세 목록(주문ID/시료ID/고객명/수량/등록시각) |
| 5.5 REJECTED는 유효한 주문이 아니므로 모니터링에서 제외 | `OrderMonitor::monitoredStatuses()`가 REJECTED를 목록에서 원천적으로 제외 |
| 5.5 재고량 확인: 시료별 현재 재고 + 여유/부족/고갈 상태 표기 | `[2] 시료 재고 현황` — 시료별 재고, 대기 수요(RESERVED 주문 수량 합), 여유/부족/고갈 판정 |
| 5.6 생산 현황 표기: 현재 생산 중인 시료 정보(주문 정보, 생산량 등) | `[3] 생산 라인 현황` — 생산 중 항목의 주문/시료/실 생산량/총 소요시간/경과시간/진행률(%) |
| 5.6 대기 주문 확인: 생산 큐(FIFO) | 생산 큐 나머지 항목을 FIFO 순서로 대기 목록 출력 |
| 5.6 규칙 3: 생산 소요 시간은 wall-clock 기준, 재시작해도 경과 시간 유지 | 큐 항목에 `startedAt`(시작 시각)만 저장하고, 조회 시점마다 `now - startedAt`으로 경과 시간을 재계산 → 프로그램을 껐다 켜도 파일의 `startedAt`만 그대로면 경과 시간이 자동으로 복원됨 |
| "실시간으로 조회" (미션1 PoC 설명) | `[4] 통합 실시간 모니터링` — 매 새로고침마다 JSON 파일을 다시 읽고(polling), 생산 경과 시간도 그 시점의 wall-clock 기준으로 재계산해 표시 |

REJECTED 상태 주문도 데이터에는 포함해 두어(더미 데이터 `O5`), 실제로 목록/집계에서 제외되는지 눈으로 확인할 수 있게 했다.

## 다른 PoC 저장소 구조 참고 내용

### ConsoleMVC-choisang-0707 (MVC 스켈레톤)에서 참고한 것
- Model(데이터만 보유) / View(콘솔 입출력만) / Controller(흐름 제어, Model-View 연결)로 계층을 분리하는 원칙을 그대로 따랐다.
- 이 PoC는 Controller 역할이 명확히 필요한 CRUD 앱이 아니라 "조회 전용 대시보드"이므로, Controller 계층을 별도로 두지 않고 `main.cpp`가 그 역할(메뉴 흐름 제어, Monitor 결과를 View에 전달)을 대신한다. 대신 **Monitor**라는 도메인 로직 계층을 새로 두어 "집계/판정" 책임을 View/main에서 분리했다(재고 여유/부족/고갈 판정, 상태별 카운트, 생산 진행률 계산 등은 전부 `Monitor/*` 네임스페이스 함수가 담당하고, `View/ConsoleView`는 그 결과를 그리기만 한다).
- `ConsoleView`라는 클래스 이름과 "View는 비즈니스 로직을 갖지 않는다"는 원칙을 그대로 재사용했다.

### DataPersistence-choisang-0707 (데이터 영속성)에서 참고한 것
- **JSON 스키마**: `Sample` 구조체(`id`, `name`, `avgProductionTime`, `yield`, `stock`)와 `to_json`/`from_json` 매핑 방식을 그대로 가져왔다. `Model/Sample.h`는 DataPersistence의 것과 필드 구성이 동일하다 — 이후 DataPersistence의 `samples.json`을 그대로 이 도구로 열어 조회할 수 있다.
- **nlohmann/json 단일 헤더 벤더링 방식**(`vendor/nlohmann/json.hpp`, v3.11.3)과 `/utf-8` MSVC 옵션, `SetConsoleOutputCP(CP_UTF8)` 콘솔 인코딩 처리 방식을 동일하게 사용했다.
- **계층 분리 방식**(Persistence/Repository처럼 "파일 I/O 전담 계층"을 따로 둔다는 원칙)을 참고해 `Data/MonitorDataStore`를 두었다. 다만 이 도구는 조회 전용이라 `save()`가 없고, 대신 매 조회 시 파일을 다시 읽는 `reload()`만 제공한다(실시간성 확보를 위한 폴링 목적).
- 다만 DataPersistence는 아직 `Order`/생산 큐 데이터를 다루지 않으므로(시료 CRUD만 검증), `Order`/`ProductionQueueEntry` 스키마는 이 PoC에서 requirement.md 4·5.3·5.4·5.6절을 근거로 새로 정의했다. 본 프로젝트 구현 시 `Sample` 스키마는 DataPersistence 것을 그대로, `Order`/생산 큐 스키마는 이 PoC에서 정의한 형태를 출발점으로 확장하는 것을 권장한다.

## 데이터 스키마 (monitor_data.json)

```json
{
  "samples": [
    { "id": "S1", "name": "WaferA", "avgProductionTime": 2.0, "yield": 0.9, "stock": 5 }
  ],
  "orders": [
    { "id": "O1", "sampleId": "S1", "customerName": "홍길동", "quantity": 3, "status": "RESERVED", "createdAt": "2026-07-15 09:00:00" }
  ],
  "productionQueue": [
    { "orderId": "O2", "sampleId": "S2", "requiredQuantity": 13, "totalProductionMinutes": 45.5, "startedAt": "2026-07-15 11:00:00" }
  ]
}
```

- `status`: `RESERVED` / `PRODUCING` / `CONFIRMED` / `RELEASE` / `REJECTED` (requirement.md 4절)
- `productionQueue`는 **FIFO 순서로 저장**된 배열이며, 배열의 0번째 항목만 `startedAt`이 채워져 있으면 "현재 생산 중"으로 간주하고 나머지는 대기 중으로 표시한다.
- `requiredQuantity` = `ceil(부족분 / 수율)`, `totalProductionMinutes` = `평균 생산시간 × requiredQuantity` (requirement.md 5.6절 계산식을 큐 항목에 미리 반영한 값으로 저장 — 이 도구는 계산기가 아니라 조회 도구이므로 계산된 결과값을 스키마에 그대로 저장하는 방식을 택했다).

## 구조

```
DataMonitor/
├── vendor/nlohmann/json.hpp        # nlohmann/json 단일 헤더 (DataPersistence PoC와 동일 버전)
├── Model/
│   ├── Sample.h                    # DataPersistence의 Sample과 동일 스키마
│   ├── Order.h                     # 주문 + 상태 enum/변환 함수
│   └── ProductionQueueEntry.h      # 생산 큐 항목
├── Data/
│   ├── MonitorDataStore.h/.cpp     # monitor_data.json 로드 전담 (조회 전용, reload()로 재조회)
│   └── TimeUtil.h                  # wall-clock 시각 문자열 파싱/경과 시간 계산
├── Monitor/
│   ├── OrderMonitor.h/.cpp         # 주문 상태별 집계/필터 (REJECTED 제외)
│   ├── InventoryMonitor.h/.cpp     # 재고 여유/부족/고갈 판정
│   └── ProductionMonitor.h/.cpp    # 생산 중/대기 큐 + 진행률 계산
├── View/
│   └── ConsoleView.h/.cpp          # 콘솔 출력 전담 (로직 없음)
├── monitor_data.json               # 데모/검증용 더미 데이터 (레포에 커밋됨)
└── main.cpp                        # 메뉴 루프, 실시간 모니터링(폴링) 진입점
```

## 기능

| 메뉴 | 내용 |
|---|---|
| `[1] 주문 상태별 현황` | 상태별(RESERVED/PRODUCING/CONFIRMED/RELEASE) 건수 + 상세 목록 (REJECTED 제외) |
| `[2] 시료 재고 현황` | 시료별 재고, 대기 수요, 여유/부족/고갈 판정 |
| `[3] 생산 라인 현황` | 현재 생산 중 항목(경과 시간·진행률 %) + FIFO 대기 큐 |
| `[4] 통합 실시간 모니터링` | 위 3가지를 한 화면에 통합, Enter로 새로고침(파일 재조회 + 경과 시간 재계산), `q`로 종료 |
| `[0]` | 종료 |

## 빌드/실행

### Visual Studio
`DataMonitor.slnx`를 열어 빌드(F5) — C++20, Console Application, `/utf-8`.

### 커맨드라인 (MSVC, Developer Command Prompt)
```
cl /std:c++20 /EHsc /utf-8 /Fe:DataMonitor.exe main.cpp Data\MonitorDataStore.cpp Monitor\OrderMonitor.cpp Monitor\InventoryMonitor.cpp Monitor\ProductionMonitor.cpp View\ConsoleView.cpp
```
실행 파일과 같은 폴더의 `monitor_data.json`을 읽으므로, `DataMonitor/` 폴더 안에서 실행해야 한다.

## 검증 결과

1. **기본 조회**: 메뉴 1/2/3 각각 정상 출력 확인 — 상태별 건수(RESERVED 2건/PRODUCING 1건/CONFIRMED 1건/RELEASE 1건, 합계 5건, REJECTED 1건은 집계에서 제외됨), 시료별 재고(S2는 재고 0·대기수요 8 → "고갈" 정상 판정), 생산 라인(큐 head인 O2만 "생산 중", O6는 "대기 큐"로 구분).
2. **wall-clock 경과 시간 검증**: 통합 실시간 모니터링(`[4]`)을 여러 차례 새로고침한 결과, 별도 재계산 로직 없이도 새로고침할 때마다 "경과 분"이 실제 흐른 시간만큼 증가함을 확인했다(예: 21.3분 → 24.3분, 새로고침 간격만큼 자동 반영). 프로그램 재시작 여부와 무관하게 `startedAt` 문자열만 유지되면 경과 시간이 항상 올바르게 복원된다.
3. **실시간(폴링) 반영 검증**: 프로그램 실행 중 외부에서 `monitor_data.json`의 `WaferC` 재고 값을 20 → 999로 직접 수정한 뒤, 도구를 재실행/새로고침하면 즉시 999로 반영됨을 확인했다(다른 프로세스가 데이터를 바꿔도 모니터링 도구가 최신 상태를 보여준다는 것을 검증).
4. **EOF/예외 처리 이슈 발견 및 수정**: 최초 구현에서 표준입력이 예기치 않게 닫히는 경우(EOF) `promptCommand()`가 빈 문자열을 계속 반환해 "알 수 없는 명령입니다"를 무한 출력하는 버그가 있었다. `!std::cin` 체크로 메인 루프에서 EOF 시 종료하도록 수정해 무한 루프를 제거했다.

## 발견한 이슈 / 설계 대안 (본 프로젝트 참고용)

- **한글 폭 정렬 문제**: `std::setw`는 바이트 폭 기준이라 한글(멀티바이트 UTF-8)이 섞인 표를 출력하면 열이 시각적으로 어긋난다(예: "시료ID" 칸이 영문 대비 좁게 보임). 본 프로젝트에서는 고정폭 정렬 대신 구분자 기반 출력이나 폭 계산 유틸(문자당 표시폭 2로 계산) 도입을 고려할 것.
- **진짜 실시간(자동 tick) vs 폴링**: 이번 PoC는 사용자가 Enter를 눌러야 새로고침되는 "수동 폴링" 방식이다. Windows 콘솔에서 `_kbhit()`/`_getch()`(conio.h)를 쓰면 키 입력 없이도 N초마다 자동 새로고침하는 진짜 실시간 대시보드가 가능하지만, 플랫폼 종속적이라 이번 PoC에서는 이식성을 우선해 제외했다. 본 프로젝트에서 자동 새로고침이 필요하면 별도 스레드 + `_kbhit` 조합을 검토.
- **"대기 수요" 정의는 설계 결정 사항**: 재고 여유/부족/고갈 판정 시 "주문 대비"의 기준을 RESERVED(아직 재고 미차감) 주문 수량 합으로 정의했다. CONFIRMED/PRODUCING은 이미 승인 시점에 재고 차감(또는 생산 큐 반영)이 끝난 주문이라 제외했다(CLAUDE.md의 "승인 시 기존 재고 소진분은 승인 즉시 차감" 규칙과 일치). 본 프로젝트에서 이 정의를 그대로 쓸지, 다른 기준(예: 전체 미출고 주문 합)을 쓸지는 재확인이 필요하다.
- **생산 큐 계산 로직은 미포함**: 이 도구는 `requiredQuantity`/`totalProductionMinutes`를 계산하지 않고 JSON에 이미 계산되어 저장된 값을 그대로 읽기만 한다. `ceil(부족분/수율)` 계산 로직 자체는 본 프로젝트(주문 승인 처리) 쪽 책임이며, 이 PoC의 범위 밖이다.
- **파일 손상/스키마 불일치 시 처리**: `MonitorDataStore::reload()`는 JSON 파싱 실패 시 기존 메모리 상태를 그대로 유지하고 `false`를 반환한다(화면이 깨지지 않도록). 다만 이번 PoC에서는 그 실패를 사용자에게 알리는 UI가 없다 — 본 프로젝트에서는 "마지막 로드 실패" 배너 등을 추가할 필요가 있다.

## 참고

- 본 PoC는 SampleOrderSystem 본 프로젝트 및 다른 PoC(ConsoleMVC, DataPersistence, DummyDataGenerator)와 분리된 별도 저장소이며, 여기서 검증된 모니터링 화면 구성과 JSON 스키마(특히 `Order`, `ProductionQueueEntry`)를 본 프로젝트의 모니터링 기능 설계 기반으로 사용한다.
