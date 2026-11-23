#include <stdio.h>
#include <string.h> // 문자열(이름)을 바꿀 때 strcpy 함수를 쓰기 위해 필요합니다.

// 1. 구조체 형식(틀) 정의: 학번, 이름, 학점을 하나로 묶습니다.
struct student {
    int ID;          // 학번
    char name[10];   // 이름
    double grade;    // 학점
};

int main(void) {
    // 2. 구조체 변수(실체) 선언 및 초기값 설정
    struct student s1 = {10, "AAA", 4.3};

    // 3. 점(.) 연산자를 이용해 구조체 안의 멤버 변수 값을 변경합니다.
    s1.ID = 123456;
    strcpy(s1.name, "Juyeop"); // 문자열은 '=' 대신 strcpy 함수로 복사해서 넣어야 합니다.
    s1.grade = 4.2;

    // 4. 변경된 학번, 이름, 학점을 각각 출력합니다.
    printf("ID: %d\n", s1.ID);
    printf("name: %s\n", s1.name);
    printf("grade: %f\n", s1.grade);

    return 0;
}