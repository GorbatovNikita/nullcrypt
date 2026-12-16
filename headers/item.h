#ifndef ITEM_H
#define ITEM_H

//Enums for item's param description
typedef enum ItemClassType
{
    SWORD,
    STAFF,
    BOW,
    SHIELD,
} ItemClassType;

typedef enum EnchantmentType
{
    STRENGTH,
    HEALTH,
    AGILITY,
    BLANK,
} EnchantmentType;

typedef enum TierType
{
    COMMON,
    RARE,
    EPIC,
    LEGENDARY,
} TierType;

// Structs that are describing Item's parameters

typedef struct Enchantment
{
    char *title;
    EnchantmentType type;
    int agility_buff;
    int strength_buff;
    int health_buff;

} Enchantment;

typedef struct ItemClass
{
    char *title;
    ItemClassType type;
    int agility_buff;
    int strength_buff;
    int health_buff;

} ItemClass;

typedef struct
{
    char *title;
    TierType type;
    float multilier;
} Tier;


typedef struct Item
{
    char title[100];
    Tier tier;
    float agility;
    float strength;
    float health;
} Item;

Item* get_random_item(
    Enchantment* _enchantment_list,
    ItemClass* _item_class_list,
    Tier* _tier_list
);
Item* get_base_items_list(
    Enchantment* _enchantment_list,
    ItemClass* _item_class_list,
    Tier* _tier_list
);

Enchantment* get_enchantment_list();
ItemClass* get_item_class_list();
Tier* get_tier_list();


int set_item(Item *item, Enchantment enchantment, ItemClass item_class, Tier tier);


#endif