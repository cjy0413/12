#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "smm_object.h"

#define BOARDFILEPATH   "marbleBoardConfig.txt"
#define MAX_PLAYER      10
#define MAX_CHARNAME    100
#define GRADUATE_CREDIT 30  // 졸업을 위해 필요한 목표 학점

// 1. 플레이어 구조체 형식 정의 (이름, 위치, 에너지, 누적 학점, 졸업 여부)
typedef struct {
    char name[MAX_CHARNAME];
    int position;
    int energy;
    int accumCredit;
    int flag_graduate;
} player_t;

// 2. 플레이어 구조체 배열 변수 선언
static player_t cur_player[MAX_PLAYER];

// 3. 플레이어 생성 및 초기화 함수
void generatePlayers(int n, int initEnergy) {
    int i;
    for (i = 0; i < n; i++) {
        printf("플레이어 %d의 이름을 입력하세요: ", i);
        scanf("%s", cur_player[i].name);
        while (getchar() != '\n'); // 입력 버퍼 비우기

        cur_player[i].position = 0;
        cur_player[i].energy = initEnergy;
        cur_player[i].accumCredit = 0;
        cur_player[i].flag_graduate = 0;
    }
}

// 주사위 굴리기 함수 (1 ~ 6 사이의 숫자 반환)
int rolldie(void) {
    return (rand() % 6) + 1;
}

// 플레이어 이동 함수 (한 칸씩 전진하며 우리집을 지날 때 에너지 보충)
void goForward(int player, int step, int board_nr) {
    int i;
    for (i = 0; i < step; i++) {
        cur_player[player].position = (cur_player[player].position + 1) % board_nr;
        
        // 이동 중 우리집(0번 칸)을 지나가거나 도착하면 에너지를 보충합니다.
        if (cur_player[player].position == 0) {
            int homeEnergy = smmObj_getNodeEnergy(0);
            cur_player[player].energy += homeEnergy;
            printf("  -> [우리집 경유] 에너지 +%d 보충! (현재 에너지: %d)\n",
                   homeEnergy, cur_player[player].energy);
        }
    }
    printf("  -> %s님이 %d칸 이동하여 [%s] 칸에 도착했습니다.\n",
           cur_player[player].name, step, smmObj_getNodeName(cur_player[player].position));
}

// 도착한 보드칸의 유형에 따라 동작을 수행하는 함수
void actionNode(int player) {
    int pos = cur_player[player].position;
    int type = smmObj_getNodeType(pos);
    int credit = smmObj_getNodeCredit(pos);
    int energy = smmObj_getNodeEnergy(pos);

    switch (type) {
        case SMMNODE_TYPE_LECTURE:
            if (cur_player[player].energy >= energy) {
                cur_player[player].energy -= energy;
                cur_player[player].accumCredit += credit;
                printf("  -> [강의 수강] %s 수강 완료! (학점 +%d, 에너지 -%d)\n",
                       smmObj_getNodeName(pos), credit, energy);
            } else {
                printf("  -> [에너지 부족] 에너지가 부족하여 %s 강의를 들을 수 없습니다.\n",
                       smmObj_getNodeName(pos));
            }
            break;

        case SMMNODE_TYPE_RESTAURANT:
            cur_player[player].energy += energy;
            printf("  -> [식당 방문] %s에서 식사! (에너지 +%d)\n",
                   smmObj_getNodeName(pos), energy);
            break;

        case SMMNODE_TYPE_HOME:
            printf("  -> [우리집 도착] 편안히 휴식을 취합니다.\n");
            break;

        default:
            printf("  -> [%s] 칸에 머무릅니다. (%s)\n",
                   smmObj_getNodeName(pos), smmObj_getTypeName(type));
            break;
    }
}

int main(void) {
    FILE *fp;
    char name[100];
    int type, credit, energy;
    int board_nr = 0;
    int player_num = 0;
    int turn = 0;

    srand((unsigned int)time(NULL)); // 매번 다른 주사위 값이 나오도록 초기화

    // 보드 설정 파일 읽기
    fp = fopen(BOARDFILEPATH, "r");
    if (fp == NULL) {
        printf("[ERROR] failed to open %s.\n", BOARDFILEPATH);
        return -1;
    }

    while (fscanf(fp, "%s %d %d %d", name, &type, &credit, &energy) == 4) {
        smmObj_genNode(name, type, credit, energy);
        board_nr++;
    }
    fclose(fp);

    // 플레이어 수 입력받기
    while (player_num < 2 || player_num > 4) {
        printf("플레이어 수를 입력하세요 (2~4명): ");
        scanf("%d", &player_num);
        while (getchar() != '\n');
    }

    // 플레이어 생성 (초기 에너지는 우리집의 에너지 값인 18로 설정)
    generatePlayers(player_num, smmObj_getNodeEnergy(0));

    // 4. 턴을 돌면서 플레이어가 동작하는 while 반복문 (졸업자가 나올 때까지 반복)
    while (1) {
        int die;
        printf("\n--- [%s의 턴] (위치: %s | 학점: %d/%d | 에너지: %d) ---\n",
               cur_player[turn].name,
               smmObj_getNodeName(cur_player[turn].position),
               cur_player[turn].accumCredit,
               GRADUATE_CREDIT,
               cur_player[turn].energy);

        die = rolldie();
        printf("  -> 주사위 결과: %d\n", die);

        goForward(turn, die, board_nr);
        actionNode(turn);

        // 졸업 학점(30학점)을 채웠는지 확인
        if (cur_player[turn].accumCredit >= GRADUATE_CREDIT) {
            cur_player[turn].flag_graduate = 1;
            printf("\n축하합니다! %s님이 총 %d학점을 달성하여 졸업했습니다!\n",
                   cur_player[turn].name, cur_player[turn].accumCredit);
            break;
        }

        // 다음 플레이어 차례로 넘기기
        turn = (turn + 1) % player_num;
    }

    return 0;
}