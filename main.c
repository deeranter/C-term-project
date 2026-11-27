#include <stdio.h>
#include <windows.h>
#include <stdlib.h> 
#include <time.h>

typedef struct {
    int current_floor;     //현재 층수
    int target_floor[5];   //목표 층수
    int direction;         //방향
    int is_moving;         //승강기 상태
    int weight;            //무게
} Elevator;
Elevator elevators[5] = {0};

typedef struct {
    int current_floor;  //현재 층수
    int target_floor;   //목표 층수
    int male;           //남자 승객 수
    int female;         //여자 승객 수
    int children;       //어린이 승객 수
    int call;           //호출 여부
    int call_evNum;     //호출한 승강기 호수
} Passengers;
Passengers agent[3] = { 0 };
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
int main(void){
    view();
}