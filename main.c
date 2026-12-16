#include <stdio.h>
#include <stdlib.h>

#include "entity.h"
#include "item.h"
#include "level.h"

int main()
{
    ClassData* base_classes = get_base_hero_classes();

    Tier* tier_list = get_tier_list();
    ItemClass* item_class_list = get_item_class_list();
    Enchantment* enchantment_list = get_enchantment_list();

    GameMode* mode = get_game_mode(2, "Medium");
    Level* cur_level = get_map(mode);

    Hero* player = get_hero(
        "Arthur", base_classes[SWORDSMAN], 1, 0,
        enchantment_list, item_class_list, tier_list
    );
    
    return 0;
}