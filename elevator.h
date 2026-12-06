#ifndef ELEVATOR_H
#define ELEVATOR_H

#include <stdio.h>
#include <windows.h>
#include <stdlib.h> 
#include <time.h>
#include <conio.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>

// ==========================================
// 1. 시스템 상수 정의
// ==========================================
#define MAX_TARGETS     20
#define MAX_ELEVATORS   5       // 최대 엘리베이터 대수
#define MAX_AGENT       5       // 최대 집단 대수 (0~4: AI, 5: 사용자)
#define MAX_WEIGHT      1450    // 최대 허용 하중 (kg)

// 운행 상태 상수 (is_moving)
#define STATE_IDLE      0       // 대기
#define STATE_MOVING    1       // 운행중
#define STATE_MAINT     2       // 점검중

// 이동 방향 상수 (direction)
#define DIR_STOP        0       // 정지
#define DIR_UP          1       // 상행 (▲)
#define DIR_DOWN        -1      // 하행 (▼)

// ==========================================
// 2. 구조체 정의
// ==========================================
typedef struct {
    int current_floor;               // 현재 층수      -> -10 ~ 100
    int target_floor[MAX_TARGETS];   // 목표 층수 큐   -> -10 ~ 100
    int target_count;                // 현재 배열에 들어있는 목표 층수 개수
    int direction;                   // 방향          -> 정지: 0 / 상승: 1 / 하강: -1
    int is_moving;                   // 승강기 상태    -> 정지: 0 / 이동중: 1 / 점검중: 2
    int weight;                      // 무게          -> 0 ~ 1450
    int wait_ticks;                  // 문 개폐 대기 시간 (1초 = 2틱, 3초 = 6틱)
} Elevator;

typedef struct {
    int current_floor;  // 현재 층수
    int target_floor;   // 목표 층수
    int direction;      // 목표 방향         -> 상승: 1 / 하강: -1
    int male;           // 남자 승객 수
    int female;         // 여자 승객 수
    int children;       // 어린이 승객 수
    int call;           // 호출 상태         -> 0: 미호출 / 1: 신규 / 2: 배차대기 / 3: 탑승중
    int call_evNum;     // 호출한 승강기 호수 (0 ~ 4)
} Passengers;

// ==========================================
// 3. 전역 배열 선언 (extern)
// ==========================================
extern Elevator elevators[MAX_ELEVATORS];
extern Passengers agent[MAX_AGENT + 1];

// ==========================================
// 4. 함수 원형 선언
// ==========================================
void view(void);
void view_lobby_panel(void);    // [추가] 로비 하단 호출/배정 패널
void view_cabin_panel(void);    // [추가] 탑승 후 단독 내부 조작 패널
void test_agent_view(void);
void clear_screen(void);
int random_floor(void);
int find_targetEv(int, int);
void agent_call(void);
void set_random_passengers(Passengers *p);
void ev_moving(void);
void push_and_sort(int, int);
void user_input(void);
void admin_menu(void);
int  read_int(const char *prompt, int *out);   // 안전한 정수 입력 (성공 0 / 실패 -1)
void format_floor(int floor, char *buf);       // view.c에서 static 제거 후 공용으로 사용

#endif // ELEVATOR_H