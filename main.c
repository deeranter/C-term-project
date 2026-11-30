#include "elevator.h"
Elevator elevators[MAX_ELEVATORS];
Passengers agent[MAX_AGENT];

int main(void){
    srand(time(NULL)); //랜덤 초기화
    for (int i = 0;i < 5;i++) {   // 엘레베이터 층수 초기화
        elevators[i].current_floor = random_floor();
    }
    while(1){
        agent_call();
        view();
        test_agent_view();
        Sleep(500);
        clear_screen();
    }
}