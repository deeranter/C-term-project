#include "elevator.h"

Elevator elevators[MAX_ELEVATORS];
Passengers agent[MAX_AGENT];

int main(void) {
    srand(time(NULL)); // 랜덤 초기화

    // 1. 엘리베이터 초기 상태 세팅
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].current_floor = random_floor();
        elevators[i].target_count = 0;          // 목표 층 큐 비움
        elevators[i].is_moving = STATE_IDLE;    // 대기 상태(0)
        elevators[i].direction = DIR_STOP;      // 정지 방향(0)
        elevators[i].weight = 0;                // 초기 하중 0kg
    }

    // 2. 승객(Agent) 배열 초기 상태 세팅
    for (int i = 0; i < MAX_AGENT; i++) {
        agent[i].call = 0;                      // 미호출 상태
        agent[i].call_evNum = -1;               // 미배정 상태
    }

    // 3. 0.5초 단위 메인 시뮬레이션 루프
    while (1) {
        agent_call();        // [1단계] 랜덤(또는 사용자) 호출 발생 및 배차(find_targetEv)
        ev_moving();         // [2단계] 호출된 층 큐 정렬(push_and_sort), 1층 이동, 승하차 및 하중 업데이트
        
        view();              // [3단계] 갱신된 엘리베이터 실시간 현황 출력
        test_agent_view();   // [4단계] 갱신된 승객 집단 현황 출력
        
        Sleep(500);          // 0.5초 대기 (1틱)
        clear_screen();      // 화면 지우기
    }

    return 0;
}