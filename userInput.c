#include "elevator.h"
#include <conio.h> // [추가] _kbhit(), _getch() 사용을 위해 필수

#define USER_IDX MAX_AGENT // 5번 인덱스를 사용자 전용으로 지정

static void flush_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void user_input(void) {
    // 1. 사용자가 승강기에 막 탑승한 경우 (call == 3 이고 아직 목적지 미입력 상태)
    if (agent[USER_IDX].call == 3 && agent[USER_IDX].target_floor == 0) {
        int dest, close_btn;
        // user_input() 내부 탑승 직후(call == 3 && target_floor == 0) 처리 부분
        clear_screen();
        printf("==================================================\n");
        printf("  [%d호기 내부 조작 패널]           현재 층: %dF\n",
               agent[USER_IDX].call_evNum + 1, agent[USER_IDX].current_floor);
        printf("==================================================\n");
        printf("  현재 탑승 하중 : %d kg / %d kg\n",
               elevators[agent[USER_IDX].call_evNum].weight, MAX_WEIGHT);
        printf("--------------------------------------------------\n");

        // (목적층 dest 및 close_btn 입력 루프는 기존과 동일) ...

        agent[USER_IDX].target_floor = dest;
        push_and_sort(agent[USER_IDX].call_evNum, dest);
        elevators[agent[USER_IDX].call_evNum].is_moving = STATE_MOVING;
        // [수정] Sleep 대신 wait_ticks 설정 (1초 = 2틱, 3초 = 6틱)
        elevators[agent[USER_IDX].call_evNum].wait_ticks = (close_btn == 1) ? 2 : 6;
        clear_screen();
        return;

        while (1) {
            printf("목표 층수를 입력하세요 (-10 ~ 100, 0층 제외): ");
            if (scanf("%d", &dest) != 1) {
                flush_input();
                printf("[예외] 숫자를 입력해 주세요.\n");
                continue;
            }
            flush_input();

            if (dest < -10 || dest > 100 || dest == 0 || dest == agent[USER_IDX].current_floor) {
                printf("[예외] 유효하지 않거나 현재 층과 같은 층입니다.\n");
                continue;
            }
            if ((agent[USER_IDX].direction == DIR_UP && dest < agent[USER_IDX].current_floor) ||
                (agent[USER_IDX].direction == DIR_DOWN && dest > agent[USER_IDX].current_floor)) {
                printf("[예외] 처음 호출하신 방향과 일치하는 층을 입력해 주세요.\n");
                continue;
            }
            break;
        }

        while (1) {
            printf("문 닫힘 버튼을 누르시겠습니까? (1: 누름[1초 후 출발] / 0: 안 누름[3초 후 출발]): ");
            if (scanf("%d", &close_btn) != 1 || (close_btn != 0 && close_btn != 1)) {
                flush_input();
                printf("[예외] 1 또는 0을 입력해 주세요.\n");
                continue;
            }
            flush_input();
            break;
        }

        agent[USER_IDX].target_floor = dest;
        push_and_sort(agent[USER_IDX].call_evNum, dest);
        elevators[agent[USER_IDX].call_evNum].is_moving = STATE_MOVING;

        printf("\n%d호기가 %d초 후 %dF(으)로 출발합니다!\n",
               agent[USER_IDX].call_evNum + 1, (close_btn == 1) ? 1 : 3, dest);
        Sleep((close_btn == 1) ? 1000 : 3000);
        clear_screen();
        return;
    }

    // 2. 평상시 키보드 입력 감지
    if (!_kbhit()) return;

    char key = _getch();
    if (key == 27) { // ESC 종료
        exit(0);
    } else if (key == '1') { // 승강기 호출
        if (agent[USER_IDX].call != 0) {
            printf("\n[안내] 이미 승강기를 호출했거나 탑승 중입니다!\n");
            Sleep(800);
            return;
        }

        int cur_f, dir;
        clear_screen(); // [추가] 호출 입력창이 깔끔하게 보이도록 화면 정리
        printf("================ [ 승강기 호출 ] ================\n");
        while (1) {
            printf("현재 계신 층수를 입력하세요 (-10 ~ 100, 0층 제외): ");
            if (scanf("%d", &cur_f) != 1) {
                flush_input();
                printf("[예외] 숫자를 입력해 주세요.\n");
                continue;
            }
            flush_input();

            if (cur_f < -10 || cur_f > 100 || cur_f == 0) {
                printf("[예외] 건물 범위(-10 ~ 100, 0층 제외)를 벗어났습니다.\n");
                continue;
            }
            break;
        }

        while (1) {
            printf("이동할 방향을 선택하세요 (1: 상행 ▲ / -1: 하행 ▼): ");
            if (scanf("%d", &dir) != 1 || (dir != DIR_UP && dir != DIR_DOWN)) {
                flush_input();
                printf("[예외] 1 또는 -1을 입력해 주세요.\n");
                continue;
            }
            flush_input();

            if ((cur_f == 100 && dir == DIR_UP) || (cur_f == -10 && dir == DIR_DOWN)) {
                printf("[예외] 해당 층에서는 선택한 방향으로 이동할 수 없습니다.\n");
                continue;
            }
            break;
        }

        agent[USER_IDX].current_floor = cur_f;
        agent[USER_IDX].target_floor = 0;
        agent[USER_IDX].direction = dir;
        agent[USER_IDX].male = 1;
        agent[USER_IDX].female = 0;
        agent[USER_IDX].children = 0;

        int ev_idx = find_targetEv(cur_f, dir);
        if (ev_idx == -1) {
            printf("\n[안내] 현재 운행 가능한 승강기가 없습니다.\n");
            Sleep(1000);
            clear_screen();
            return;
        }

        agent[USER_IDX].call_evNum = ev_idx;
        agent[USER_IDX].call = 2;
        push_and_sort(ev_idx, cur_f);
        elevators[ev_idx].is_moving = STATE_MOVING;

        printf("\n>>> [%d호기]가 배정되어 %dF(으)로 이동을 시작합니다! <<<\n", ev_idx + 1, cur_f);
        Sleep(1200);
        clear_screen();
    }
}