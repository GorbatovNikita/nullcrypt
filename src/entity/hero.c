#include "entity.h"
#include "constant.h"

#include <stdlib.h>
#include <string.h>

ClassData* get_base_hero_classes() {
    ClassData* hero_classes = malloc(sizeof(ClassData) * HERO_CLASS_AMOUNT);

    hero_classes[MAGE].agility = MAGE_AGILITY;
    hero_classes[MAGE].health = MAGE_HEALTH;
    hero_classes[MAGE].strength = MAGE_STRENGTH;
    hero_classes[MAGE].class_identifier = MAGE;

    hero_classes[SWORDSMAN].agility = SWORDSMAN_AGILITY;
    hero_classes[SWORDSMAN].health = SWORDSMAN_HEALTH;
    hero_classes[SWORDSMAN].strength = SWORDSMAN_STRENGTH;
    hero_classes[SWORDSMAN].class_identifier = SWORDSMAN;

    hero_classes[ARCHER].agility = ARCHER_AGILITY;
    hero_classes[ARCHER].health = ARCHER_HEALTH;
    hero_classes[ARCHER].strength = ARCHER_STRENGTH;
    hero_classes[ARCHER].class_identifier = ARCHER;

    return hero_classes;
}

Hero* get_hero(char *name, ClassData class_data){
    Hero* hero = malloc(sizeof(Hero));

    strcat(hero->name, name);

    hero->class_data = class_data;
    hero->experience = 0;
    hero->level = 1;
    hero->load_capacity = HERO_BASE_LOAD_CAPACITY;

    return hero;
}
