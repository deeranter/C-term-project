#include "elevator.h"

void agent_call(void) {
    // 0.5초마다 10% 확률로 새로운 승객 집단 호출 발생
    if ((rand() % 100) < 10) {
        for (int i = 0; i < 5; i++) {
            // 현재 비어있는(미호출 상태) 에이전트 슬롯 탐색
            if (agent[i].call == 0) {
                agent[i].call = 1;
                
                // 1. 출발 층 및 목표 층 랜덤 설정 (0층 제외, 출발 != 목표)
                agent[i].current_floor = random_floor();
                do {
                    agent[i].target_floor = random_floor();
                } while (agent[i].current_floor == agent[i].target_floor);
                
                // 2. 방향 설정 (상승: 1, 하강: -1)
                agent[i].direction = (agent[i].target_floor > agent[i].current_floor) ? 1 : -1;
                
                // 3. 인원수 랜덤 생성
                set_random_passengers(&agent[i]);
                
                // 4. 최적 엘리베이터 배차
                agent[i].call_evNum = find_targetEv(agent[i].current_floor, agent[i].direction);
                
                break; // 한 틱에 한 집단만 생성하도록 루프 탈출
            }
        }
    }
}
void set_random_passengers(Passengers *p) {
    // 1. 랜덤 인원 생성 (0명만 나오는 경우 방지를 위해 최소 1명 이상 보장)
    // 최대 하중 초과 테스트가 잘 일어나도록 넉넉한 범위(예: 0~15명)로 설정
    do {
        p->male = rand() % 16;      // 0 ~ 15명
        p->female = rand() % 16;    // 0 ~ 15명
        p->children = rand() % 11;  // 0 ~ 10명
    } while (p->male + p->female + p->children == 0);
}