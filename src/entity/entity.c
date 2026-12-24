#include "entity.h"
#include "util.h"

#include <stdlib.h>

void attack(float *health, int damage)
{
    if (health == NULL || damage < 0)
        return;

    *health -= damage;

    if (*health < 0)
        *health = 0;
}

float get_damage(ClassData class_data, int dice_value)
{
    if (dice_value < 1 || dice_value > 6)
        return 0;

    return class_data.strength * dice_value;
}