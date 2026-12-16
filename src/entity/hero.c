#include "entity.h"
#include "constant.h"
#include "item.h"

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

int _set_hero_inventory(Hero *hero, Item* base_item_list)
{
    switch (hero->class_data.class_identifier)
    {
    case SWORDSMAN:
        hero->item_list[0] = base_item_list[0];
        break;

    case MAGE:
        hero->item_list[0] = base_item_list[1];
        break;

    case ARCHER:
        hero->item_list[0] = base_item_list[2];
        break;
    
    default:
        break;
    }

    return EXIT_SUCCESS;
}

Hero* get_hero(
    char *name, 
    ClassData class_data, int level, int expirience,
    Enchantment* _enchantment_list,
    ItemClass* _item_class_list,
    Tier* _tier_list)
{
    Hero* hero = malloc(sizeof(Hero));

    strcat(hero->name, name);

    hero->class_data = class_data;
    hero->experience = expirience;
    hero->level = level;
    hero->load_capacity = HERO_BASE_LOAD_CAPACITY;

    hero->item_list = malloc(sizeof(Item) * HERO_BASE_LOAD_CAPACITY);

    _set_hero_inventory(hero, get_base_items_list(
        _enchantment_list, 
        _item_class_list,
        _tier_list));

    return hero;
}
