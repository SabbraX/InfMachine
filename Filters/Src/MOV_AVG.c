#include <stdio.h>
#include "MOV_AVG.h"
/*
 * Başlangıç pozisyonunu ayarlama fonksiyonu
 */
void initMovAVG(mov_AVG* movingAVG) {
    for (int i = 0; i < MOV_AVG_BUFF_SIZE; i++)
    movingAVG->buffer[i] = 0;
    movingAVG->track = 0;
    movingAVG->total = 0;
    movingAVG->count = 0;
}
/*
 * Hareketli ortalamanın hesaplanması
 */
float movingAVG(mov_AVG* movingAVG, int add) {

    movingAVG->total -= movingAVG->buffer[movingAVG->track];

    movingAVG->buffer[movingAVG->track] = add;
    movingAVG->total += add;

    movingAVG->track = (movingAVG->track + 1) % MOV_AVG_BUFF_SIZE;

    if (movingAVG->count < MOV_AVG_BUFF_SIZE)
        movingAVG->count++;
    
    return (float)movingAVG->total / movingAVG->count;
}
