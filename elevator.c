#include "elevator.h"

int random_floor(void) { // 랜덤 층수 뽑아주는 함수
    int floor = rand() % 110 - 10;
    if (floor >= 0) { floor += 1; }
    return floor;
}

int find_targetEv(int agent_floor){
    int targetEv = -1;
    int min = 200;
    for(int i=0; i<5; i++){
        if(elevators[i].is_moving == 0){    // 정지라면
            int floors_diff = abs(elevators[i].current_floor - agent_floor);
            if (floors_diff < min) {        //층수의 차가 최솟값보다 작다면
                min = floors_diff;          //이 층수의 차를 최솟값으로 정하고
                targetEv = i;               //이 승강기를 타겟으로 삼는다
            }
        }
        else if(elevators[i].is_moving == 1){       //운행중이라면
            if(elevators[i].direction == 1){        //방향이 상승인가
                if(elevators[i].current_floor - agent_floor < 0){
                    int floors_diff = abs(elevators[i].current_floor - agent_floor);
                    if (floors_diff < min) {        //층수의 차가 최솟값보다 작다면
                        min = floors_diff;          //이 층수의 차를 최솟값으로 정하고
                        targetEv = i;               //이 승강기를 타겟으로 삼는다
                    }
                }
            }
            else if(elevators[i].direction == -1){  //방향이 하강인가
                if(elevators[i].current_floor - agent_floor > 0){
                    int floors_diff = abs(elevators[i].current_floor - agent_floor);
                    if (floors_diff < min) {        //층수의 차가 최솟값보다 작다면
                        min = floors_diff;          //이 층수의 차를 최솟값으로 정하고
                        targetEv = i;               //이 승강기를 타겟으로 삼는다
                    }
                }
            }
        }
    }
    return targetEv;
}