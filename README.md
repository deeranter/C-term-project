# 🏢 Elevator Management System (승강기 관리 프로그램)

C언어 기반의 **실시간 다중 엘리베이터 제어 및 시뮬레이션 프로그램 (TUI)**입니다.  
지하 10층(`B10F`)부터 지상 100층(`100F`) 규모의 건물에서 다수의 엘리베이터 배차 알고리즘, 승객 하중 제한 시뮬레이션, 비동기 사용자 호출 및 관리자 보안·점검 제어 기능을 콘솔 환경에서 실시간으로 제공합니다[cite: 2, 3, 5].

---

## 📌 프로젝트 개요

* **과목명:** C프로그래밍 (텀프로젝트)[cite: 2, 3]
* **개발 언어:** C (C11 표준)[cite: 4]
* **개발 및 실행 환경:** Windows / Visual Studio Code (MSVC `cl.exe`, UTF-8)[cite: 2, 5]
* **UI 환경:** Text-based User Interface (Console / Terminal)[cite: 2, 4]

---

## ⚙️ 주요 기능 및 스펙

### 1. 건물 및 엘리베이터 기본 사양
* **운행 구간:** 지하 10층(`B10F`) ~ 지상 100층(`100F`) *(0층 제외 보정 적용)*[cite: 4, 5]
* **운행 대수:** 기본 5대 운영 *(확장 가능 구조)*[cite: 5]
* **이동 속도:** 층당 `0.5초` (`Sleep(500)` 틱 기반 실시간 주행)[cite: 3, 5]
* **문 개폐 대기:** 탑승 후 `[문 닫힘]` 버튼 입력 시 `1초` 후 출발 / 미입력 시 `3초` 후 자동 출발[cite: 3, 5]

### 2. 지능형 배차 및 경유지 정렬 엔진 (`elevator.c`)
* **최단 거리 및 진행 방향 일치 배차 (`find_targetEv`):**
  * 점검 중(`STATE_MAINT`)이거나 최대 허용 하중(`1,450kg`)을 초과하는 호기를 배차 후보에서 즉시 제외합니다[cite: 12].
  * 대기 중인 호기 중 최단 거리 호기를 탐색하며, 동일 방향(`DIR_UP` / `DIR_DOWN`)으로 이동 중인 호기가 먼저 도달할 수 있는 경우 우선 배정합니다[cite: 3, 12].
* **방향별 우선순위 정렬 큐 (`push_and_sort`):**
  * 다중 승객 합승 시 역주행을 방지하기 위해 경유지 배열(`target_floor[20]`)을 상행 시 오름차순, 하행 시 내림차순으로 정렬하여 순차 정차합니다[cite: 2, 5].

### 3. 랜덤 승객 트래픽 및 하중 제어 (`agent.c`)
* **비동기 랜덤 호출 (`agent_call` / `random_timing`):**
  * AI 전용 슬롯(`agent[0] ~ agent[4]`)을 통해 임의의 출발 층, 목적지 층, 이동 방향을 가진 가상 승객 집단이 주기적으로 생성됩니다[cite: 5, 10].
* **하중 기반 탑승 인원 자동 조절 (`set_random_passengers`):**
  * 최대 허용 하중: **`1,450kg`**[cite: 3, 4]
  * 승객 유형별 하중 기준: **성인 남성(`75kg`)**, **성인 여성(`55kg`)**, **어린이(`20kg`)**[cite: 3, 4]
  * 생성된 집단의 총 하중이 `1,450kg`을 초과하면 한계 하중 이하가 될 때까지 인원을 자동으로 감축합니다[cite: 3, 5].

### 4. 비동기 사용자 인터페이스 (`userInput.c`)
* **실시간 루프 무중단 입력 (`_kbhit`):**
  * 시뮬레이션 루프가 멈추지 않은 상태에서 키 입력을 감지하여 사용자 전용 슬롯(`agent[5]`)을 통해 외부 호출(출발 층·방향) 및 탑승 후 목적지·문 닫힘 버튼을 처리합니다[cite: 2, 9].

### 5. 관리자 모드 및 보안 (`admin.c`, `admin_pw.txt`)
* **파일 기반 비밀번호 인증 및 변경:**
  * `admin_pw.txt`와 연동하여 관리자 메뉴 진입 시 비밀번호를 검증합니다[cite: 1, 3].
  * 비밀번호 변경 시 **8자리 이상, 숫자 1개 이상, 특수문자 1개 이상** 포함 정책을 검증하고 파일에 영구 저장합니다[cite: 3, 4].
* **점검 모드 제어 및 관제:**
  * 특정 호기를 `점검중` 상태로 전환 및 해제할 수 있으며, 점검 중인 호기는 배차에서 제외됩니다[cite: 3, 4].
  * 전체 운행 유지를 위해 **동시 점검 가능 대수는 최대 4대**로 제한됩니다[cite: 3, 4].

---

## 🏗️ 아키텍처 및 프로젝트 구조

### 디렉토리 구조
```text
c-term-project/
├── .vscode/
│   └── tasks.json          # 다중 .c 일괄 컴파일 및 UTF-8 빌드 설정
├── main.c                  # 프로그램 진입점, 전역 배열 할당, 0.5초 메인 루프 제어
├── elevator.h              # 시스템 매크로 상수, Elevator/Passengers 구조체, extern 선언
├── elevator.c              # 배차 탐색(find_targetEv), 정렬 큐(push_and_sort), 주행 엔진(ev_moving)
├── agent.c                 # 랜덤 승객 트래픽 생성 및 하중(1,450kg) 제한 로직
├── userInput.c             # 비동기 사용자 호출, 목적지 설정 및 문 닫힘 대기 입력 처리
├── admin.c                 # 관리자 비밀번호 인증·변경, 점검 호기(최대 4대) 제어
├── view.c                  # TUI 실시간 엘리베이터 현황판 및 승객 상태 렌더링
├── admin_pw.txt            # 관리자 비밀번호 저장 파일
├── .gitignore              # 빌드 산출물(.exe, .obj, .pdb 등) Git 제외 설정
└── README.md               # 프로젝트 개요 및 빌드 가이드
```[cite: 1, 2, 5, 8]

### 모듈별 역할 및 핵심 기술
| 파일명 | 주요 역할 | 적용된 자료구조 및 핵심 기법 |
| :--- | :--- | :--- |
| **`elevator.h`** | 전역 상수, 구조체 및 함수 인터페이스 정의 | 헤더 가드(`#ifndef`), `extern` 전역 데이터 공유 모델[cite: 1, 5, 8] |
| **`main.c`** | 전역 상태 초기화 및 0.5초 단위 메인 루프 실행 | Single Source of Truth 기반 생산자-소비자 루프 (`Sleep(500)`)[cite: 1, 5, 9] |
| **`elevator.c`** | 최적 호기 배차 및 층간 이동·승하차 엔진 | 조건부 가지치기 선형 탐색, 방향별 버블 정렬 큐, 유한 상태 기계(FSM)[cite: 1, 2, 5] |
| **`agent.c`** | AI 승객 집단 생성 및 무게 계산 | Call-by-Reference 포인터 연산, 한계 하중(`1,450kg`) 역산 감축[cite: 1, 5, 10] |
| **`userInput.c`** | 외부 호출, 목적지 입력 및 문 개폐 제어 | `<conio.h>` `_kbhit()` 비동기 폴링, 사용자 전용 슬롯(`agent[5]`) 분리[cite: 1, 2, 9] |
| **`admin.c`** | 관리자 인증, 비밀번호 정책 검증 및 점검 제어 | 파일 입출력(`FILE*`), 문자열 유효성 검증, 동시 점검 대수(4대) 제한[cite: 1, 2, 5] |
| **`view.c`** | 실시간 콘솔 대시보드 TUI 출력 | `sprintf()` 선조합 및 `%-Ns` 고정 폭 지정자, ANSI 화면 갱신[cite: 1, 6, 8] |

---

## 🚀 빌드 및 실행 방법

### 1. 저장소 클론
```bash
git clone [https://github.com/deeranter/c-term-project.git](https://github.com/deeranter/c-term-project.git)
cd c-term-project
```[cite: 1, 4]

### 2. Visual Studio Code (MSVC 컴파일러)
1. VS Code에서 프로젝트 루트 폴더를 엽니다[cite: 8].
2. `main.c` 파일을 선택한 상태에서 **`Ctrl + F5`** (또는 우측 상단 실행 버튼)를 누르면 `.vscode/tasks.json` 설정에 따라 모든 `.c` 파일이 일괄 컴파일 및 실행됩니다[cite: 1, 8].

### 3. 터미널 직접 컴파일 (MSVC / GCC)
* **Windows (Developer Command Prompt / MSVC):**
  ```bash
  cl /Zi /EHsc /utf-8 /nologo *.c /Fe:elevator_sim.exe
  elevator_sim.exe
  ```[cite: 8]
* **Windows (MinGW GCC):**
  ```bash
  gcc -finput-charset=UTF-8 -fexec-charset=UTF-8 *.c -o elevator_sim.exe
  elevator_sim.exe
  ```[cite: 4]

> **실행 주의사항:** 관리자 인증 기능을 정상적으로 사용하려면 실행 파일과 동일한 작업 디렉토리에 `admin_pw.txt` 파일이 존재해야 합니다[cite: 1].