#include "elevator.h"

#define USER_IDX MAX_AGENT   // 5번 인덱스 = 사용자

// 안전한 정수 입력: 성공 0, 실패 -1 (문자열/범위/EOF 예외 처리)
int read_int(const char *prompt, int *out) {
    char buf[64];
    char *end;

    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL) return -1;   // EOF/입력 오류

    errno = 0;
    long v = strtol(buf, &end, 10);
    if (end == buf || errno == ERANGE) return -1;             // 숫자 아님/범위 초과
    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\n' && *end != '\0') return -1;              // 뒤에 쓰레기 문자
    if (v < -100000 || v > 100000) return -1;

    *out = (int)v;
    return 0;
}

// 탑승 직후: 목적층 + 문 닫힘 버튼 입력
static void cabin_input(void) {
    Passengers *u = &agent[USER_IDX];
    int ev_idx = u->call_evNum;
    int dest, close_btn;
    char cur_str[10];

    if (ev_idx < 0 || ev_idx >= MAX_ELEVATORS) return;   // 방어 코드

    clear_screen();
    format_floor(elevators[ev_idx].current_floor, cur_str);
    printf("==================================================\n");
    printf("  [%d호기 내부 조작 패널]           현재 층: %s\n", ev_idx + 1, cur_str);
    printf("==================================================\n");
    printf("  현재 탑승 하중 : %d kg / %d kg\n", elevators[ev_idx].weight, MAX_WEIGHT);
    printf("--------------------------------------------------\n");

    // 목적층 입력
    while (1) {
        if (read_int("목표 층수를 입력하세요 (-10 ~ 100, 0층 제외): ", &dest) != 0) {
            printf("[예외] 숫자를 입력해 주세요.\n");
            continue;
        }
        if (dest < -10 || dest > 100 || dest == 0) {
            printf("[예외] 건물 범위(-10 ~ 100, 0층 제외)를 벗어났습니다.\n");
            continue;
        }
        if (dest == u->current_floor) {
            printf("[예외] 현재 층과 같은 층입니다.\n");
            continue;
        }
        if ((u->direction == DIR_UP && dest < u->current_floor) ||
            (u->direction == DIR_DOWN && dest > u->current_floor)) {
            printf("[예외] 처음 호출하신 방향과 일치하는 층을 입력해 주세요.\n");
            continue;
        }
        break;
    }

    // 문 닫힘 버튼
    u->target_floor = dest;
    push_and_sort(ev_idx, dest);
    elevators[ev_idx].is_moving = STATE_MOVING;
    elevators[ev_idx].wait_ticks = 6;   // 기본: 3초(6틱) 후 자동 출발
    clear_screen();
}

// 승강기 호출: 현재 층은 agent[5].current_floor 를 그대로 사용 (기본 1층)
static void call_elevator(void) {
    Passengers *u = &agent[USER_IDX];
    int cur_f = u->current_floor;
    int dir;
    char cur_str[10];

    format_floor(cur_f, cur_str);
    clear_screen();
    printf("================ [ 승강기 호출 ] ================\n");
    printf("현재 계신 층: %s\n", cur_str);

    if (cur_f == 100) {            // 최상층 → 하행만 가능
        dir = DIR_DOWN;
        printf("최상층이므로 하행(▼)으로 호출합니다.\n");
    } else if (cur_f == -10) {     // 최하층 → 상행만 가능
        dir = DIR_UP;
        printf("최하층이므로 상행(▲)으로 호출합니다.\n");
    } else {
        while (1) {
            if (read_int("이동할 방향을 선택하세요 (1: 상행 ▲ / -1: 하행 ▼): ", &dir) != 0 ||
                (dir != DIR_UP && dir != DIR_DOWN)) {
                printf("[예외] 1 또는 -1을 입력해 주세요.\n");
                continue;
            }
            break;
        }
    }

    int ev_idx = find_targetEv(cur_f, dir);
    if (ev_idx == -1) {
        printf("\n[안내] 현재 운행 가능한 승강기가 없습니다.\n");
        Sleep(1000);
        clear_screen();
        return;
    }

    u->target_floor = 0;
    u->direction = dir;
    u->male = 1; u->female = 0; u->children = 0;
    u->call_evNum = ev_idx;
    u->call = 2;                                  // 배차 완료/도착 대기
    push_and_sort(ev_idx, cur_f);
    elevators[ev_idx].is_moving = STATE_MOVING;

    printf("\n>>> [%d호기]가 배정되어 %s(으)로 이동을 시작합니다! <<<\n", ev_idx + 1, cur_str);
    Sleep(1200);
    clear_screen();
}

void user_input(void) {
    Passengers *u = &agent[USER_IDX];

    // 1. 막 탑승한 상태 (목적층 미입력)
    if (u->call == 3 && u->target_floor == 0) {
        cabin_input();
        return;
    }
    if (u->call == 3) {
        int ev_idx = u->call_evNum;
        if (_kbhit()) {
            int k = _getch();                       // 키는 항상 소비 (버퍼 잔류 방지)
            if ((k == 'c' || k == 'C') &&
                ev_idx >= 0 && ev_idx < MAX_ELEVATORS &&
                elevators[ev_idx].wait_ticks > 2) { // 남은 시간이 1초 초과일 때만 단축
                elevators[ev_idx].wait_ticks = 2;   // 누른 시점부터 1초(2틱) 후 출발
            }
        }
        return;
    }

    // 2. 평상시 키 입력 (논블로킹)
    if (!_kbhit()) return;
    int key = _getch();

    if (key == 27) {                 // ESC: 종료
        exit(0);
    } else if (key == '1') {         // 승강기 호출
        if (u->call != 0) {
            printf("\n[안내] 이미 승강기를 호출했거나 탑승 중입니다!\n");
            Sleep(800);
            return;
        }
        call_elevator();
    } else if (key == '2') {         // 관리자 모드
        if (u->call != 0) {
            printf("\n[안내] 호출/탑승 중에는 관리자 모드에 들어갈 수 없습니다.\n");
            Sleep(800);
            return;
        }
        admin_menu();
        clear_screen();
    }
}