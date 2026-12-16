#include "item.h"
#include "constant.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>


ItemClass* get_item_class_list()
{
    ItemClass* item_class_list = malloc(sizeof(ItemClass) * ITEM_CLASS_AMOUNT);

    // setting sword

    ItemClass sword;
    sword.agility_buff = -1;
    sword.strength_buff = 2;
    sword.health_buff = 1;
    sword.title = "Меч";
    sword.type = SWORD;

    // setting staff

    ItemClass staff;
    staff.agility_buff = -1;
    staff.strength_buff = 3;
    staff.health_buff = 0;
    staff.title = "Посох";
    staff.type = STAFF;

    // setting bow

    ItemClass bow;
    bow.agility_buff = 1;
    bow.strength_buff = 2;
    bow.health_buff = 0;
    bow.title = "Лук";
    bow.type = BOW;

    // setting shield

    ItemClass shield;
    shield.agility_buff = -1;
    shield.strength_buff = 0;
    shield.health_buff = 3;
    shield.title = "Щит";
    shield.type = SHIELD;

    // setting list

    item_class_list[SWORD] = sword;
    item_class_list[STAFF] = staff;
    item_class_list[BOW] = bow;
    item_class_list[SHIELD] = shield;

    return item_class_list;
}

Enchantment* get_enchantment_list()
{
    Enchantment* enchantment_list = malloc(sizeof(Enchantment) * ENCHANTMENT_AMOUNT);

    //setting strength

    Enchantment strength;
    strength.agility_buff = 0;
    strength.health_buff = 0;
    strength.strength_buff = 1;
    strength.title = " Силы";
    strength.type = STRENGTH;

    //setting agility
    
    Enchantment agility;
    agility.agility_buff = 1;
    agility.health_buff = 0;
    agility.strength_buff = 0;
    agility.title = " Ловкости";
    agility.type = AGILITY;

    //setting health
    
    Enchantment health;
    health.agility_buff = 0;
    health.health_buff = 1;
    health.strength_buff = 0;
    health.title = " Здоровья";
    health.type = HEALTH;
    
    //setting blank enchantment

    Enchantment blank;
    blank.agility_buff = 0;
    blank.health_buff = 0;
    blank.strength_buff = 0;
    blank.title = "";
    blank.type = BLANK;
    

    //setting list

    enchantment_list[STRENGTH] = strength;
    enchantment_list[AGILITY] = agility;
    enchantment_list[HEALTH] = health;
    enchantment_list[BLANK] = blank;

    return enchantment_list;
}

Tier* get_tier_list()
{
    //setting common

    Tier* tier_list = malloc(sizeof(Tier) * TIER_AMOUNT);

    Tier common;
    common.title = "Обычный ";
    common.multilier = 1;
    common.type = COMMON;
    
    //setting rare
    
    Tier rare;
    rare.title = "Редкий ";
    rare.multilier = 1.5;
    rare.type = RARE;
     
    //setting epic
    
    Tier epic;
    epic.title = "Эпический ";
    epic.multilier = 2;
    epic.type = EPIC;
     
    //setting legendary
    
    Tier legendary;
    legendary.title = "Легендарный ";
    legendary.multilier = 3;
    legendary.type = LEGENDARY;


    tier_list[COMMON] = common;
    tier_list[RARE] = rare;
    tier_list[EPIC] = epic;
    tier_list[LEGENDARY] = legendary;

    return tier_list;
}


Item* get_random_item(
    Enchantment* _enchantment_list,
    ItemClass* _item_class_list,
    Tier* _tier_list)
{
    Item* item = malloc(sizeof(Item));

    int enchantment_idx, item_class_idx, tier;
    char title[100] = "";

    enchantment_idx = rand() % ENCHANTMENT_AMOUNT;
    item_class_idx = rand() % ITEM_CLASS_AMOUNT;
    tier = rand() % 100 + 1;

    Enchantment enchantment = _enchantment_list[enchantment_idx];
    ItemClass item_class = _item_class_list[item_class_idx];
    Tier item_tier;
    

    if(tier <= 2)
    {
        item_tier = _tier_list[LEGENDARY];
    }    
    else if(tier > 2 && tier <= 10)
    {
        item_tier = _tier_list[EPIC];
    }
    else if(tier > 10 && tier <= 25)
    {
        item_tier = _tier_list[RARE];
    }
    else
    {
        item_tier = _tier_list[COMMON];
    }

    snprintf(title, sizeof(title), "%s%s%s",
         item_tier.title, item_class.title, enchantment.title);

    
    item->title[0] = '\0';
    item->agility = (item_class.agility_buff + enchantment.agility_buff) * item_tier.multilier;
    item->strength = (item_class.strength_buff + enchantment.strength_buff) * item_tier.multilier;
    item->health = (item_class.health_buff + enchantment.health_buff) * item_tier.multilier;
    item->tier = item_tier;

    strcat(item->title, title);

    return item;

}

int set_item(Item *item, Enchantment enchantment, ItemClass item_class, Tier item_tier)
{
    char title[100] = "";

    item->title[0] = '\0';
    item->agility = (item_class.agility_buff + enchantment.agility_buff) * item_tier.multilier;
    item->strength = (item_class.strength_buff + enchantment.strength_buff) * item_tier.multilier;
    item->health = (item_class.health_buff + enchantment.health_buff) * item_tier.multilier;
    item->tier = item_tier;

    snprintf(title, sizeof(title), "%s%s%s",
         item_tier.title, item_class.title, enchantment.title);

    strcat(item->title, title);

    return EXIT_SUCCESS;
         
}

Item* get_base_items_list(
    Enchantment* _enchantment_list,
    ItemClass* _item_class_list,
    Tier* _tier_list)
{

    //setting up a base sword
    Item* items = malloc(sizeof(Item) * BASE_ITEM_AMOUNT);
    set_item(&items[0], _enchantment_list[BLANK], _item_class_list[SWORD], _tier_list[COMMON]);

    //setting up a base staff
    set_item(&items[1], _enchantment_list[BLANK], _item_class_list[STAFF], _tier_list[COMMON]);

    //setting up a base bow
    set_item(&items[2], _enchantment_list[BLANK], _item_class_list[BOW], _tier_list[COMMON]);

    return items;
}
