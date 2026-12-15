#ifndef ENTITY_H
#define ENTITY_H

#include "item.h"

typedef enum{
    SWORDSMAN,
    ARCHER,
    MAGE,
} ClassHero;

typedef enum{
    ORC,
    GOBLIN,
    DRAGON,
    SLIME,
} ClassEntity;

typedef struct {
    int class_identifier;
    float strength;
    float agility;
    float health;
} ClassData;

typedef struct{
    ClassData class_data;

    char name[11];
    int level;
    int experience;
    int load_capacity;
    Item *item_list;

} Hero;

typedef struct{
    ClassData class_data;

    char name[11];
    int level;

} Enemy;


ClassData* get_base_entity_classes();
ClassData* get_base_hero_classes();

Hero* get_hero(char *name, ClassData class_data);


#endif