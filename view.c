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