#include "elevator.h"

int random_floor(void) { // 랜덤 층수 뽑아주는 함수
    int floor = rand() % 110 - 10;
    if (floor >= 0) { floor += 1; }
    return floor;
}