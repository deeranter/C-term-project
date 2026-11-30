#include "elevator.h"

Elevator elevators[MAX_ELEVATORS];
Passengers agent[MAX_AGENT + 1];

int main(void) {
    srand(time(NULL));

    // 1. 엘리베이터 초기 상태 세팅
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].current_floor = random_floor();
        elevators[i].target_count = 0;
        elevators[i].is_moving = STATE_IDLE;
        elevators[i].direction = DIR_STOP;
        elevators[i].weight = 0;
        elevators[i].wait_ticks = 0;
    }

    // 2. 승객(Agent) 배열 초기 상태 세팅 ([0]: 사용자, [1~4]: 랜덤 AI)
    for (int i = 0; i < MAX_AGENT; i++) {
        agent[i].call = 0;
        agent[i].call_evNum = -1;
    }

    // 3. 0.5초 단위 메인 시뮬레이션 루프
    while (1) {
        user_input();        // [신규] 키보드 입력 감지 및 탑승 시 목적지 입력 처리
        agent_call();        // [기존] i = 1 ~ MAX_AGENT-1 까지만 랜덤 호출 발생
        ev_moving();         // [기존] 이동, 승하차 및 wait_ticks 대기 처리

        view();              // 엘리베이터 실시간 현황
        test_agent_view();   // 승객 및 사용자 상태 현황

        // [신규] 하단 사용자 UX 안내 바
        printf("\n--------------------------------------------------------------------------------\n");
        if (agent[0].call == 0) {
            printf(" [메뉴]  1: 승강기 호출하기   |   2: 관리자 모드   |   ESC: 종료\n");
        } else if (agent[0].call == 1 || agent[0].call == 2) {
            printf(" [안내]  %d호기 배정 완료! 현재 %dF에서 승강기 도착을 기다리는 중...\n", 
                   agent[0].call_evNum + 1, agent[0].current_floor);
        } else if (agent[0].call == 3) {
            printf(" [안내]  %d호기 탑승 중! 목적지(%dF)로 이동하고 있습니다.\n", 
                   agent[0].call_evNum + 1, agent[0].target_floor);
        }
        printf("--------------------------------------------------------------------------------\n");

        Sleep(500);
        clear_screen();
    }

    return 0;
}