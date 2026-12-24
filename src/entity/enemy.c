#include "entity.h"
#include "constant.h"

#include <stdlib.h>

ClassData* get_base_entity_classes(){
    ClassData *enemy_classes = malloc(
        sizeof(ClassData) * ENEMY_CLASS_AMOUNT
    );

    if (enemy_classes == NULL)
        return NULL;
    
    enemy_classes[ORC].agility = ORC_AGILITY;
    enemy_classes[ORC].health = ORC_HEALTH;
    enemy_classes[ORC].strength = ORC_STRENGTH;
    enemy_classes[ORC].class_identifier = ORC;

    enemy_classes[GOBLIN].agility = GOBLIN_AGILITY;
    enemy_classes[GOBLIN].health = GOBLIN_HEALTH;
    enemy_classes[GOBLIN].strength = GOBLIN_STRENGTH;
    enemy_classes[GOBLIN].class_identifier = GOBLIN;

    enemy_classes[DRAGON].agility = DRAGON_AGILITY;
    enemy_classes[DRAGON].health = DRAGON_HEALTH;
    enemy_classes[DRAGON].strength = DRAGON_STRENGTH;
    enemy_classes[DRAGON].class_identifier = DRAGON;

    enemy_classes[SLIME].agility = SLIME_AGILITY;
    enemy_classes[SLIME].health = SLIME_HEALTH;
    enemy_classes[SLIME].strength = SLIME_STRENGTH;
    enemy_classes[SLIME].class_identifier = SLIME;

    return enemy_classes;
}
