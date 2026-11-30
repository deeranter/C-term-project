#include "elevator.h"

int random_floor(void) { // 랜덤 층수 뽑아주는 함수
    int floor = rand() % 110 - 10;
    if (floor >= 0) { floor += 1; }
    return floor;
}

// agent_floor: 승객 출발 층, agent_dir: 승객 이동 방향 (1: 상승, -1: 하강)
int find_targetEv(int agent_floor, int agent_dir) {
    int targetEv = -1;  // 배차 가능한 승강기가 없을 때를 대비해 -1로 초기화
    int min = 200;

    for (int i = 0; i < 5; i++) {
        // 1. 점검 중(2)인 승강기는 즉시 제외
        if (elevators[i].is_moving == 2 || elevators[i].weight == 1450) {
            continue;
        }

        int floors_diff = abs(elevators[i].current_floor - agent_floor);
        if ((elevators[i].current_floor > 0 && agent_floor < 0) || (elevators[i].current_floor < 0 && agent_floor > 0)) {
            floors_diff -= 1; //계산 오차 제거 
        }

        // 2. 대기(정지) 상태인 경우
        if (elevators[i].is_moving == 0) {
            if (floors_diff < min) {
                min = floors_diff;
                targetEv = i;
            }
        }
        // 3. 운행 중인 경우 (승객의 이동 방향과 엘리베이터 진행 방향이 같아야 함)
        else if (elevators[i].is_moving == 1 && elevators[i].direction == agent_dir) {
            // 상승 중이며 승객보다 아래층(또는 같은 층)에 있는 경우
            if (elevators[i].direction == 1 && elevators[i].current_floor <= agent_floor) {
                // <= min을 사용하여 정지 상태와 거리가 같을 때 이동 중인 승강기를 우선 배정
                if (floors_diff <= min) {
                    min = floors_diff;
                    targetEv = i;
                }
            }
            // 하강 중이며 승객보다 위층(또는 같은 층)에 있는 경우
            else if (elevators[i].direction == -1 && elevators[i].current_floor >= agent_floor) {
                if (floors_diff <= min) {
                    min = floors_diff;
                    targetEv = i;
                }
            }
        }
    }

    return targetEv; // -1이 반환되면 호출하는 곳에서 대기 처리
}
