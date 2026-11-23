#include <stdio.h>
#include <math.h> // 제곱근(루트)을 구하는 sqrt() 함수를 쓰기 위해 추가합니다.

// 1. x좌표와 y좌표를 하나로 묶는 point 구조체 정의
struct point {
    int x;
    int y;
};

int main(void) {
    // 2. 두 점 p1, p2 구조체 변수와 계산에 필요한 변수들을 선언합니다.
    struct point p1, p2;
    int xdiff, ydiff;
    double dist;

    // 3. 점(.) 연산자를 이용해 각 구조체 안의 x, y에 좌표를 입력받습니다.
    printf("input p1 coordinate (x y) : ");
    scanf("%d %d", &p1.x, &p1.y);

    printf("input p2 coordinate (x y) : ");
    scanf("%d %d", &p2.x, &p2.y);

    // 4. x좌표 차이와 y좌표 차이를 구합니다.
    xdiff = p2.x - p1.x;
    ydiff = p2.y - p1.y;

    // 5. 피타고라스 정리를 이용해 거리를 계산합니다 (sqrt는 루트 계산 함수).
    dist = sqrt(xdiff * xdiff + ydiff * ydiff);

    // 6. 계산된 거리를 출력합니다.
    printf("distance: %f\n", dist);

    return 0;
}