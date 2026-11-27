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

int main(void){
    printf("hello world");
}