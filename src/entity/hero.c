#include "entity.h"
#include "constant.h"
#include "item.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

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

int _set_hero_inventory(Hero *hero, Item *base_item_list)
{
    if (hero == NULL || base_item_list == NULL)
        return EXIT_FAILURE;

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
            return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

int add_item(Hero *hero, Item item)
{
    if (hero == NULL)
        return 0;

    if (hero->item_count >= hero->load_capacity) {
        printf("Inventory is full!\n");
        return 0;
    }

    Item *new_list = realloc(
        hero->item_list,
        sizeof(Item) * (hero->item_count + 1)
    );

    if (new_list == NULL) {
        printf("Failed to allocate inventory memory!\n");
        return 0;
    }

    hero->item_list = new_list;

    hero->item_list[hero->item_count] = item;

    hero->item_count++;

    hero->max_health += item.health;

    if (hero->class_data.health > hero->max_health)
        hero->class_data.health = hero->max_health;

    return 1;
}

Hero* get_hero(
    char *name,
    ClassData class_data,
    int level,
    int experience,
    Enchantment* _enchantment_list,
    ItemClass* _item_class_list,
    Tier* _tier_list
)
{
    if (name == NULL ||
        strlen(name) == 0 ||
        strlen(name) > 10 ||
        _enchantment_list == NULL ||
        _item_class_list == NULL ||
        _tier_list == NULL)
        return NULL;

    if (class_data.class_identifier < SWORDSMAN ||
        class_data.class_identifier > MAGE)
        return NULL;

    Hero *hero = calloc(1, sizeof(Hero));

    if (hero == NULL)
        return NULL;

    strcpy(hero->name, name);

    hero->class_data = class_data;
    hero->level = level;
    hero->experience = experience;
    hero->load_capacity = HERO_BASE_LOAD_CAPACITY;

    hero->item_list = calloc(
        HERO_BASE_LOAD_CAPACITY,
        sizeof(Item)
    );

    if (hero->item_list == NULL) {
        free(hero);
        return NULL;
    }

    Item *base_items = get_base_items_list(
        _enchantment_list,
        _item_class_list,
        _tier_list
    );

    if (base_items == NULL) {
        free(hero->item_list);
        free(hero);
        return NULL;
    }

    if (_set_hero_inventory(hero, base_items) != EXIT_SUCCESS) {
        free(base_items);
        free(hero->item_list);
        free(hero);
        return NULL;
    }

    free(base_items);

    hero->item_count = 1;

    hero->max_health = hero->class_data.health;

    for (int i = 0; i < hero->item_count; i++)
    {
        hero->max_health += hero->item_list[i].health;
    }

    hero->class_data.health = hero->max_health;

    return hero;
}
