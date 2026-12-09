#include "elevator.h"

// 층수 포맷팅 내부 헬퍼 (-3 -> "B3F", 15 -> "15F")
void format_floor(int floor, char *buf) {
    if (floor < 0) {
        sprintf(buf, "B%dF", abs(floor));
    } else {
        sprintf(buf, "%dF", floor);
    }
}

// 0층 제외 실제 층수 차이 계산 내부 헬퍼
static int calc_floor_gap(int f1, int f2) {
    int diff = abs(f1 - f2);
    if ((f1 > 0 && f2 < 0) || (f1 < 0 && f2 > 0)) {
        diff -= 1;
    }
    return diff;
}

// =========================================================
// 1. 기존 전체 엘리베이터 실시간 현황표 (로비 & 관리자 화면용)
// =========================================================
void view(void) {
    char floor_str[10];
    char weight_str[20];

    printf("==================================================\n");
    printf("          전체 엘리베이터 실시간 현황\n");
    printf("==================================================\n");
    printf(" %-6s %-8s %-10s %-8s %-15s\n", "호기", "현재층", "상태", "방향", "하중");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < MAX_ELEVATORS; i++) {
        printf(" %d호    ", i + 1);

        format_floor(elevators[i].current_floor, floor_str);
        printf("%-8s ", floor_str);

        if (elevators[i].is_moving == STATE_IDLE) {
            printf("%-10s ", "대기");
        } else if (elevators[i].is_moving == STATE_MOVING) {
            printf("%-10s ", "운행중");
        } else {
            printf("%-10s ", "점검중");
        }

        if (elevators[i].direction == DIR_STOP) {
            printf("%-8s ", "■");
        } else if (elevators[i].direction == DIR_UP) {
            printf("%-8s ", "▲");
        } else {
            printf("%-8s ", "▼");
        }

        if (elevators[i].is_moving == STATE_MAINT) {
            sprintf(weight_str, "-");
        } else if (elevators[i].weight == 0) {
            sprintf(weight_str, "0kg");
        } else {
            sprintf(weight_str, "%dkg/1450kg", elevators[i].weight);
        }
        printf("%-15s\n", weight_str);
    }
    printf("==================================================\n");
}

// =========================================================
// 2. [신규] 로비 호출 및 배정 대기 하단 패널 (view() 바로 아래 출력)
// =========================================================
void view_lobby_panel(void) {
    Passengers *user = &agent[MAX_AGENT];
    char user_f_str[10], ev_f_str[10];
    format_floor(user->current_floor, user_f_str);
    printf("\n==================================================\n");
    printf("  ELEVATOR CONTROL SYSTEM          로비 호출 단말\n");
    printf("==================================================\n");

    if (user->call == 0) {
        // 미호출 상태: 조작 메뉴 출력
        printf("  현재 위치: %s\n\n", user_f_str);   // 추가
        printf("  원하시는 작업을 선택하세요.\n\n");
        printf("     [ 1 ] 승강기 호출하기 (층수 및 방향 선택)\n");
        printf("     [ 2 ] 관리자 모드 진입\n");
        printf("     [ESC] 프로그램 종료\n");
        printf("==================================================\n");
    } else if (user->call == 1 || user->call == 2) {
        // 배정 완료 후 승강기 도착 대기 상태
        int ev_idx = user->call_evNum;
        int remain_floors = calc_floor_gap(elevators[ev_idx].current_floor, user->current_floor);
        double eta_sec = remain_floors * 0.5;

        
        format_floor(elevators[ev_idx].current_floor, ev_f_str);

        printf("  [배정 결과]  호출 층수: %s (%s)\n", 
               user_f_str, (user->direction == DIR_UP) ? "▲ 위로" : "▼ 아래로");
        printf("--------------------------------------------------\n");
        printf("  ▶ 귀하의 호출에 [%d호기]가 배정되었습니다.\n", ev_idx + 1);
        printf("  ▶ %d호기 현재 위치 : %s\n", ev_idx + 1, ev_f_str);
        printf("  ▶ 도착까지 남은 층수: %d개층 (약 %.1f초)\n", remain_floors, eta_sec);
        printf("==================================================\n");
    }
}

// =========================================================
// 3. [신규] 탑승 후 내부 조작 패널 (다른 승강기 상태는 숨김)
// =========================================================
void view_cabin_panel(void) {
    Passengers *user = &agent[MAX_AGENT];
    int ev_idx = user->call_evNum;
    if (ev_idx < 0 || ev_idx >= MAX_ELEVATORS) return;

    Elevator *ev = &elevators[ev_idx];
    char cur_f_str[10], tar_f_str[10];
    format_floor(ev->current_floor, cur_f_str);
    format_floor(user->target_floor, tar_f_str);

    const char *dir_icon = (ev->direction == DIR_UP) ? "▲" :
                           (ev->direction == DIR_DOWN) ? "▼" : "■";

    printf("==================================================\n");
    printf("  [%d호기 내부 조작 패널]           현재 층: %s %s\n", ev_idx + 1, cur_f_str, dir_icon);
    printf("==================================================\n");
    printf("  현재 탑승 하중 : %d kg / %d kg\n", ev->weight, MAX_WEIGHT);
    printf("  입력된 목적층  : %s\n", (user->target_floor == 0) ? "선택 대기중" : tar_f_str);
    printf("--------------------------------------------------\n");

    if (ev->wait_ticks > 0) {
        int remain_sec = (ev->wait_ticks + 1) / 2;
        printf("  문 닫힘 대기 중... 출발까지: %d 초\n", remain_sec);
        printf("  [C] 문 닫힘 버튼 (누르면 1초 후 출발 / 미입력 시 자동 출발)\n");
    } else if (user->target_floor != 0) {
        int remain_floors = calc_floor_gap(ev->current_floor, user->target_floor);
        printf("  목적층(%s)으로 이동 중... (남은 층수: %d개층)\n", tar_f_str, remain_floors);
    }
    printf("==================================================\n");
}

void clear_screen(void) {
    printf("\033[H\033[J");
}