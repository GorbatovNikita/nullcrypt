#ifndef ENTITY_H
#define ENTITY_H

#include "item.h"

typedef enum{

    // Hero Classes
    SWORDSMAN,
    ARCHER,
    MAGE,

    // Enemy Classes
    ORC,
    GOBLIN,
    DRAGON,
    SLIME,

} Class;

typedef struct {
    Class class_identifier;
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


#endif