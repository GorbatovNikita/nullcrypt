#include "util.h"

#include <stdlib.h>
#include <time.h>

void delay(int time_millis)
{
    clock_t start = clock();

    while ((clock() - start) * 1000 / CLOCKS_PER_SEC < time_millis)
    {
        
    }
}


void shuffle(int *array, int size)
{
    int rand_idx, temp;

    for(int i = size - 1; i > 0; i--)
    {
        rand_idx = rand() % (i + 1);
        temp = array[i];
        array[i] = array[rand_idx];
        array[rand_idx] = temp;
    }
}

short int roll_dice()
{
    return rand() % 6 + 1;
}
