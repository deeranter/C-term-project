#include "elevator.h"
Elevator elevators[MAX_ELEVATORS];
Passengers agent[MAX_AGENT];

int main(void){
    srand(time(NULL)); //랜덤 초기화
    for (int i = 0;i < 5;i++) {   // 엘레베이터 층수 초기화
        elevators[i].current_floor = random_floor();
        agent[i].current_floor = random_floor();
        do {
            agent[i].target_floor = random_floor(); //현재 층수와 목표 층수가 달라질때까지 뽑아라
        } while (agent[i].current_floor == agent[i].target_floor);
        agent[i].direction = (agent[i].current_floor - agent[i].target_floor < 0) ? 1 : -1; //목표 방향 지정
    }
    while(1){
        view();
        test_agent_view();
        Sleep(500);
        clear_screen();
    }
}