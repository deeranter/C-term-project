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
    }

    // 2. 승객(Agent) 배열 초기 상태 세팅 ([0~4]: 랜덤 AI, [5]: 사용자)
    // [수정] i <= MAX_AGENT 로 변경하여 agent[5]까지 반드시 초기화!
    for (int i = 0; i <= MAX_AGENT; i++) {
        agent[i].call = 0;
        agent[i].call_evNum = -1;
        agent[i].target_floor = 0;
    }

    // 3. 0.5초 단위 메인 시뮬레이션 루프
    while (1) {
        user_input();        // 1. 사용자 키 입력 및 탑승 시 목적지 입력 처리
        agent_call();        // 2. 랜덤 AI(0~4) 호출 발생 및 배차
        ev_moving();         // 3. 이동, 승하차(0~5) 업데이트

        view();              // 4. 엘리베이터 실시간 현황
        test_agent_view();   // 5. 승객 및 사용자 상태 현황

        // [수정] agent[0] -> agent[MAX_AGENT] 로 통일!
        printf("\n--------------------------------------------------------------------------------\n");
        if (agent[MAX_AGENT].call == 0) {
            printf(" [메뉴]  1: 승강기 호출하기   |   ESC: 프로그램 종료\n");
        } else if (agent[MAX_AGENT].call == 1 || agent[MAX_AGENT].call == 2) {
            printf(" [안내]  %d호기 배정 완료! 현재 %dF에서 승강기 도착을 기다리는 중...\n", 
                   agent[MAX_AGENT].call_evNum + 1, agent[MAX_AGENT].current_floor);
        } else if (agent[MAX_AGENT].call == 3) {
            printf(" [안내]  %d호기 탑승 중! 목적지(%dF)로 이동하고 있습니다.\n", 
                   agent[MAX_AGENT].call_evNum + 1, agent[MAX_AGENT].target_floor);
        }
        printf("--------------------------------------------------------------------------------\n");

        Sleep(500);
        clear_screen();
    }

    return 0;
}