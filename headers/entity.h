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
} ClassEnemy;

typedef struct {
    int class_identifier;
    float strength;
    float agility;
    float health;
} ClassData;

typedef struct{
    ClassData class_data;

    float max_health;

    char name[11];
    int level;
    int experience;

    int load_capacity;
    Item *item_list;
    int item_count;

} Hero;

typedef struct{
    ClassData class_data;

    char name[11];
    int level;

} Enemy;


ClassData* get_base_entity_classes();
ClassData* get_base_hero_classes();

Hero* get_hero(char *name, 
    ClassData class_data, int level, int experience,
    Enchantment* _enchantment_list,
    ItemClass* _item_class_list,
    Tier* _tier_list
);

int add_item(Hero *hero, Item item);

void attack(float* health, int damage);
float get_damage(ClassData class_data, int dice_value);

#endif