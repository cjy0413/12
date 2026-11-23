#include <stdio.h>
#include <string.h>
#include "smm_object.h"

#define MAX_NODE        100
#define MAX_CHARNAME    100
#define MAX_NODETYPE    7

static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "gotoLab",
    "foodChance",
    "festival"
};

// 1. 구조체 형식 정의 (typedef struct 활용)[cite: 80, 81]
typedef struct {
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
} smmObject_t;

// 2. 구조체 배열 변수 선언 (전역 변수 형태)[cite: 80, 81]
static smmObject_t boardnode[MAX_NODE];
static int smmObj_noNode = 0;

// 3. 기존 함수의 수정 및 새로 작성
void smmObj_genNode(char* name, int type, int credit, int energy) {
    strcpy(boardnode[smmObj_noNode].name, name);
    boardnode[smmObj_noNode].type = type;
    boardnode[smmObj_noNode].credit = credit;
    boardnode[smmObj_noNode].energy = energy;
    smmObj_noNode++;
}

char* smmObj_getNodeName(int node_nr) {
    return boardnode[node_nr].name;
}

int smmObj_getNodeType(int node_nr) {
    return boardnode[node_nr].type;
}

int smmObj_getNodeCredit(int node_nr) {
    return boardnode[node_nr].credit;
}

int smmObj_getNodeEnergy(int node_nr) {
    return boardnode[node_nr].energy;
}

char* smmObj_getTypeName(int type) {
    return smmNodeName[type];
}