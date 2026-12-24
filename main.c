#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "entity.h"
#include "item.h"
#include "level.h"
#include "ui.h"
#include "util.h"
#include "game.h"
#include "save.h"

// ClassData* base_classes = get_base_hero_classes();

//     Tier* tier_list = get_tier_list();
//     ItemClass* item_class_list = get_item_class_list();
//     Enchantment* enchantment_list = get_enchantment_list();

//     size_t save_count = 0;

//     GameMode mode = {0};
//     Hero player = {0};

//     load_game("Arthur", &mode, &player);

//     printf("%d\n", player.item_count);

//     char **saves = get_save_list(&save_count);

//     for(int i = 0; i < save_count; i++)
//     {
//         printf("%s\n", saves[i]);
//     }

int main()
{
    srand((unsigned int)time(NULL));

    Option main_menu_options[] = {
            {"New Game", start_game},
            {"Load Game", load_game_menu},
            {"Leave Game", leave_game},
            {NULL, NULL}
        };

    show_logo();

    show_main_menu(main_menu_options);
    
    
    return 0;
}