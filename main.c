#include <stdio.h>
#include "smm_object.h"

#define BOARDFILEPATH "marbleBoardConfig.txt"

int main(void) {
    FILE *fp;
    char name[100];
    int type, credit, energy;
    int board_nr = 0;
    int i;

    fp = fopen(BOARDFILEPATH, "r");
    if (fp == NULL) {
        printf("[ERROR] failed to open %s.\n", BOARDFILEPATH);
        return -1;
    }

    printf("Reading board component......\n");
    while (fscanf(fp, "%s %d %d %d", name, &type, &credit, &energy) == 4) {
        // 구조체 배열에 보드칸 하나씩 생성하여 저장[cite: 82]
        smmObj_genNode(name, type, credit, energy);
        board_nr++;
    }
    fclose(fp);
    printf("Total number of board nodes: %i\n\n", board_nr);

    // 4. 수정 코드의 검증: 접근 함수들을 이용해 구조체 안의 값을 꺼내 확인합니다[cite: 78, 82].
    for (i = 0; i < board_nr; i++) {
        printf("node %2d: %s (%s) - credit:%d, energy:%d\n",
               i,
               smmObj_getNodeName(i),
               smmObj_getTypeName(smmObj_getNodeType(i)),
               smmObj_getNodeCredit(i),
               smmObj_getNodeEnergy(i));
    }

    return 0;
}