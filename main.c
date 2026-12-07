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

    // 2. 승객(Agent) 배열 초기 상태 세팅 (0~5 모두 초기화)
    for (int i = 0; i <= MAX_AGENT; i++) {
        agent[i].call = 0;
        agent[i].call_evNum = -1;
        agent[i].target_floor = 0;
    }
    agent[MAX_AGENT].current_floor = 1;
    // 3. 0.5초 단위 메인 시뮬레이션 루프
    while (1) {
        user_input();        // 1. 사용자 입력 처리
        agent_call();        // 2. 랜덤 AI(0~4) 호출 발생
        ev_moving();         // 3. 승강기 이동 및 승하차(0~5) 처리

        // [화면 레이아웃 분기]
        if (agent[MAX_AGENT].call == 3) {
            // 탑승 후에는 외부 승강기 표(view)를 숨기고 내부 조작 패널만 단독 출력!
            view_cabin_panel();
        } else {
            // 로비 호출 및 대기 중에는 전체 승강기 현황표 + 하단 배정 정보 출력
            view();
            view_lobby_panel();
        }

        Sleep(500);
        clear_screen();
    }

    return 0;
}