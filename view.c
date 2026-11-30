#include "elevator.h"

void view(void) {
    char floor_str[10];   // 임시 저장용 층수 문자열 ("B10F", "100F" 등)
    char weight_str[20];  // 임시 저장용 하중 문자열 ("1450kg/1450kg" 등)

    printf("==================================================\n");
    printf("          전체 엘리베이터 실시간 현황\n");
    printf("==================================================\n");

    // 헤더 출력 (한글 1글자 = 콘솔 2칸 기준으로 폭 맞춤)
    printf(" %-6s %-8s %-10s %-8s %-15s\n", "호기", "현재층", "상태", "방향", "하중");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < 5; i++) {
        // 1. 호기 출력 (예: "1호   ")
        printf(" %d호    ", i+1);

        // 2. 승강기 현재층수 문자열 조립 후 8칸 왼쪽 정렬 출력
        if (elevators[i].current_floor < 0) { 
            sprintf(floor_str, "B%dF", abs(elevators[i].current_floor)); 
        } else {
            sprintf(floor_str, "%dF", elevators[i].current_floor);
        }
        printf("%-8s ", floor_str);

        // 3. 운행 상태 출력 10칸 왼쪽 정렬
        if (elevators[i].is_moving == 0) {
            printf("%-10s ", "대기");
        } else if (elevators[i].is_moving == 1) {
            printf("%-10s ", "운행중");
        } else {
            printf("%-10s ", "점검중");
        }

        // 4. 방향 8칸 왼쪽 정렬 출력
        if (elevators[i].direction == 0) {
            printf("%-8s ", "■");
        } else if (elevators[i].direction == 1) {
            printf("%-8s ", "▲");
        } else {
            printf("%-8s ", "▼");
        }

        // 5. 하중 출력
        if (elevators[i].is_moving == 2) {
            sprintf(weight_str, "-");
        } else if (elevators[i].weight == 0) {
            sprintf(weight_str, "0kg");
        } else {
            sprintf(weight_str, "%dkg/1450kg", elevators[i].weight);
        }
        printf("%-15s\n", weight_str);
    }
}

void clear_screen(void) { // 화면 지워주는 함수
    printf("\033[H\033[J");
}

void test_agent_view(void) {
    char cur_str[10];      // 현재 층 문자열 ("B10F", "100F" 등)
    char tar_str[10];      // 목표 층 문자열
    char pax_str[25];      // 승객 구성 문자열 ("남2 여1 아1")
    char weight_str[15];   // 총 하중 문자열 ("225kg")
    char ev_str[15];       // 호출 호수 문자열 ("1호기" 또는 "-")

    printf("\n================================================================================\n");
    printf("                           승객(Agent) 실시간 테스트 현황\n");
    printf("================================================================================\n");
    printf(" %-6s %-8s %-8s %-6s %-18s %-10s %-10s %-10s\n", 
           "그룹", "현재층", "목표층", "방향", "인원(남/여/아)", "총하중", "호출상태", "배정호기");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < 5; i++) {
        // 1. 그룹 번호
        printf(" #%d     ", i + 1);

        // 2. 현재 층수 포맷팅 (지하/지상 구분)
        if (agent[i].current_floor < 0) {
            sprintf(cur_str, "B%dF", abs(agent[i].current_floor));
        } else {
            sprintf(cur_str, "%dF", agent[i].current_floor);
        }
        printf("%-8s ", cur_str);

        // 3. 목표 층수 포맷팅
        if (agent[i].target_floor < 0) {
            sprintf(tar_str, "B%dF", abs(agent[i].target_floor));
        } else {
            sprintf(tar_str, "%dF", agent[i].target_floor);
        }
        printf("%-8s ", tar_str);

        // 4. 목표 방향 (전각 기호 2칸 통일로 줄 밀림 방지)
        if (agent[i].direction == 1) {
            printf("%-6s ", "▲");
        } else if (agent[i].direction == -1) {
            printf("%-6s ", "▼");
        } else {
            printf("%-6s ", "■");
        }

        // 5. 승객 인원 구성 (남/여/어린이)
        sprintf(pax_str, "남:%d 여:%d 아:%d", agent[i].male, agent[i].female, agent[i].children);
        printf("%-18s ", pax_str);

        // 6. 총 하중 계산 (남 75kg, 여 55kg, 어린이 20kg)
        int total_weight = (agent[i].male * 75) + (agent[i].female * 55) + (agent[i].children * 20);
        sprintf(weight_str, "%dkg", total_weight);
        printf("%-10s ", weight_str);

        // 7. 호출 여부 (call: 1이면 호출중, 0이면 대기/미호출)
        if (agent[i].call == 1) {
            printf("%-10s ", "호출중");
        } 
        else if(agent[i].call == 2){
            printf("%-10s ", "이동중");
        }
        else {
            printf("%-10s ", "미호출");
        }

        // 8. 호출한 승강기 호수 (호출 상태일 때만 호기 표시)
        // 주의: call_evNum에 인덱스(0~4)가 들어있다면 +1, 호기 번호(1~5)가 직접 들어있다면 그대로 출력
        if (agent[i].call == 1 && agent[i].call_evNum >= 0) {
            sprintf(ev_str, "%d호기", agent[i].call_evNum+1); 
        } else {
            sprintf(ev_str, "-");
        }
        printf("%-10s\n", ev_str);
    }
    printf("================================================================================\n");
}