#ifndef INC_MOV_AVG_H
#define INC_MOV_AVG_H

//#include "main.h"
#include "stm32f407xx.h"

#define MOV_AVG_BUFF_SIZE       10

typedef struct mov_AVG {
    int buffer[MOV_AVG_BUFF_SIZE];
    int track;
    int total;
    int count;
} mov_AVG;

void initMovAVG(mov_AVG* movingAVG);
float movingAVG(mov_AVG* movingAVG, int add);

#endif
