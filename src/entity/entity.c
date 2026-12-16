#include "entity.h"
#include "util.h"

#include <stdlib.h>

void attack(float* health, int damage){
    health -= damage;
}

float get_damage(ClassData class_data, int dice_value){
    float damage = class_data.strength;
    damage *= (dice_value - 8) / 10;
    
    int random_value = rand() % 100 + 1;

    if(random_value > (15 / class_data.agility))
    {
        return random_value;
    }

    return 0;
}