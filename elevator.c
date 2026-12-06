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
// 함수 1. [큐 푸쉬 + 방향별 자동 정렬]
void push_and_sort(int ev_idx, int new_floor) {
    Elevator *ev = &elevators[ev_idx];

    // 1. 중복 체크 및 큐 뒤에 삽입
    for (int i = 0; i < ev->target_count; i++) {
        if (ev->target_floor[i] == new_floor) return;
    }
    if (ev->target_count >= MAX_TARGETS) return;
    ev->target_floor[ev->target_count++] = new_floor;

    // 2. 진행 방향 결정 (정지 상태였다면 첫 목표 층 기준으로 방향 설정)
    int dir = ev->direction;
    if (dir == DIR_STOP) {
        dir = (new_floor > ev->current_floor) ? DIR_UP : DIR_DOWN;
    }

    // 3. 버블 정렬로 목표 배열 재배열 (상행: 오름차순, 하행: 내림차순)
    for (int i = 0; i < ev->target_count - 1; i++) {
        for (int j = 0; j < ev->target_count - 1 - i; j++) {
            int swap = (dir == DIR_UP) ? (ev->target_floor[j] > ev->target_floor[j + 1])
                                       : (ev->target_floor[j] < ev->target_floor[j + 1]);
            if (swap) {
                int temp = ev->target_floor[j];
                ev->target_floor[j] = ev->target_floor[j + 1];
                ev->target_floor[j + 1] = temp;
            }
        }
    }
}

// 함수 2. [승강기 이동 및 승하차 엔진] (0.5초마다 메인 루프에서 호출)
void ev_moving(void) {
    // (1) 신규 호출(call == 1)된 승객의 출발 층 & 도착 층을 큐에 넣고 정렬
    for (int i = 0; i < MAX_AGENT; i++) {
        if (agent[i].call == 1) {
            int ev_idx = agent[i].call_evNum;
            if (ev_idx < 0 || ev_idx >= MAX_ELEVATORS || elevators[ev_idx].is_moving == STATE_MAINT) {
                // 배정 불가/점검 중 → 재배차 시도 후 다음 틱에 다시 처리
                agent[i].call_evNum = find_targetEv(agent[i].current_floor, agent[i].direction);
                continue;
            }

            push_and_sort(ev_idx, agent[i].current_floor);
            push_and_sort(ev_idx, agent[i].target_floor);
            elevators[ev_idx].is_moving = STATE_MOVING;
            agent[i].call = 2; // 2: 큐 등록 완료 (승강기 도착 대기 중)
        }
    }

    // (2) 각 승강기별 이동, 도착 시 Pop, 승하차 및 하중 처리
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        if (elevators[i].is_moving != STATE_MOVING) continue;

        // 문 닫힘 대기 시간이 남아있으면 1틱(0.5초) 차감하고 이동 보류
        if (elevators[i].wait_ticks > 0) {
            elevators[i].wait_ticks--;
            continue;
        }

        // 항상 정렬된 배열의 맨 앞([0])을 향해 1층 이동 (0층 제외 보정)
        int next_floor = elevators[i].target_floor[0];
        elevators[i].direction = (next_floor > elevators[i].current_floor) ? DIR_UP :
                                 (next_floor < elevators[i].current_floor) ? DIR_DOWN : DIR_STOP;

        if (elevators[i].direction != DIR_STOP) {
            elevators[i].current_floor += elevators[i].direction;
            if (elevators[i].current_floor == 0) {
                elevators[i].current_floor += elevators[i].direction;
            }
        }

        // 목표 층 도착 시 큐에서 제거(Pop) 및 승하차 처리
        if (elevators[i].current_floor == elevators[i].target_floor[0]) {
            // [Pop] 맨 앞 요소 제거하고 뒤 요소들 한 칸씩 앞으로 당기기
            for (int k = 0; k < elevators[i].target_count - 1; k++) {
                elevators[i].target_floor[k] = elevators[i].target_floor[k + 1];
            }
            elevators[i].target_count--;

            // 현재 층에서 내릴 승객과 탈 승객 처리
            for (int j = 0; j <= MAX_AGENT; j++) {
                if (agent[j].call_evNum != i) continue;
                int p_weight = (agent[j].male * 75) + (agent[j].female * 55) + (agent[j].children * 20);

                // [하차] 탑승 중(3)인 승객이 목적지 도착
                if (agent[j].call == 3 && elevators[i].current_floor == agent[j].target_floor) {
                    elevators[i].weight -= p_weight;
                    if (elevators[i].weight < 0) elevators[i].weight = 0;
                    if (j == MAX_AGENT) agent[j].current_floor = agent[j].target_floor; // 사용자 위치 유지
                    agent[j].call = 0;
                    agent[j].call_evNum = -1;
                }
                // [승차] 대기 중(2)인 승객의 출발 층 도착 (최대 하중 체크)
                else if (agent[j].call == 2 && elevators[i].current_floor == agent[j].current_floor) {
                    if (elevators[i].weight + p_weight <= MAX_WEIGHT) {
                        elevators[i].weight += p_weight;
                        agent[j].call = 3;   // 3: 탑승 완료
                    }
                }
            }
        }

        // 모든 경유지 처리 완료 시 정지 상태로 전환
        if (elevators[i].target_count == 0) {
            elevators[i].is_moving = STATE_IDLE;
            elevators[i].direction = DIR_STOP;
        }
    }
}
