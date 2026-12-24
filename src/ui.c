#include "ui.h"
#include "util.h"
#include "level.h"
#include "constant.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

void show_main_menu(Option *main_menu_options)
{
    int choice;
    char input[32];

    
    int option_count = 0;

    while (main_menu_options[option_count].name != NULL) {
        option_count++;
    }

    while (1) {

        printf("\n");

        
        printf("+-----------------------------------+\n");
        printf("|            MAIN MENU              |\n");
        printf("+-----------------------------------+\n");

        
        for (int i = 0; i < option_count; i++) {
            printf("| %2d. %-30s |\n",
                   i + 1,
                   main_menu_options[i].name);
        }

        printf("+-----------------------------------+\n");

        printf("Choose an option: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            continue;
        }

        char *end;
        errno = 0;
        long value = strtol(input, &end, 10);

        if (end == input || errno == ERANGE ||
            value < 1 || value > option_count) {
            printf("Invalid option. Try again.\n");
            continue;
        }

        
        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r') {
            end++;
        }

        if (*end != '\0') {
            printf("Invalid option. Try again.\n");
            continue;
        }

        choice = (int)value;

        
        if (main_menu_options[choice - 1].function != NULL) {
            main_menu_options[choice - 1].function();
        }
    }
}

void show_logo(){

    char* logo[] = {
        ",ggg, ,ggggggg,                                 ,gggg,                                          \n",
        "dP\"\"Y8,8P\"\"\"\"\"Y8b              ,dPYb, ,dPYb,   ,88\"\"\"Y8b,                                   I8   \n",
        "Yb, `8dP'     `88              IP'`Yb IP'`Yb  d8\"     `Y8                                   I8   \n",
        " `\"  88'       88              I8  8I I8  8I d8'   8b  d8                                88888888\n",
        "     88        88              I8  8' I8  8',8I    \"Y88P'                                   I8   \n",
        "     88        88  gg      gg  I8 dP  I8 dP I8'           ,gggggg,  gg     gg  gg,gggg,     I8   \n",
        "     88        88  I8      8I  I8dP   I8dP  d8            dP\"\"\"\"8I  I8     8I  I8P\"  \"Yb    I8   \n",
        "     88        88  I8,    ,8I  I8P    I8P   Y8,          ,8'    8I  I8,   ,8I  I8'    ,8i  ,I8,  \n",
        "     88        Y8,,d8b,  ,d8b,,d8b,_ ,d8b,_ `Yba,,_____,,dP     Y8,,d8b, ,d8I ,I8 _  ,d8' ,d88b,\n",
        "     88        `Y88P'\"Y88P\"`Y88P'\"Y888P'\"Y88  `\"Y88888888P      `Y8P\"\"Y88P\"888PI8 YY88888P8P\"\"Y8\n",
        "                                                                         ,d8I' I8                \n",
        "                                                                       ,dP'8I  I8                \n",
        "                                                                      ,8\"  8I  I8                \n",
        "                                                                      I8   8I  I8                \n",
        "                                                                      `8, ,8I  I8                \n",
        "                                                                       `Y8P\"   I8                \n"
    };

    system("clear");

    for(int i = 0; i < 16; i++)
    {
        system("clear");
        for(int j = 15 - i; j < 16; j++)
        {
            printf("%s", logo[j]);
        }
        delay(250);
        
    }
}


void show_level(Level level){
    switch (level.type)
    {
        case CLEAR:
            printf("CLEAR");
            break;

        case ENCOUNTER:
            printf("ENCOUNTER");
            break;

        case TREASURE:
            printf("TREASURE");
            break;
        
        default:
            printf("what the fuck");
            break;

    }
}

void show_inventory(const Hero *hero)
{
    if (hero == NULL)
        return;

    printf("\n");
    printf("+---------------------------------------------------------------+\n");
    printf("|                         INVENTORY                             |\n");
    printf("+---------------------------------------------------------------+\n");

    if (hero->item_count == 0) {
        printf("|                       Inventory is empty                      |\n");
        printf("+---------------------------------------------------------------+\n");
        return;
    }

    printf("| %-18s | %-7s | %-7s | %-7s |\n",
           "ITEM",
           "STR",
           "AGI",
           "HP");

    printf("+--------------------+---------+---------+---------+\n");

    for (int i = 0; i < hero->item_count; i++) {
        Item *item = &hero->item_list[i];

        printf("| %-18.18s | %7.1f | %7.1f | %7.1f |\n",
               item->title,
               item->strength,
               item->agility,
               item->health);
    }

    printf("+--------------------+---------+---------+---------+\n");

    printf("Items: %d / %d\n",
           hero->item_count,
           hero->load_capacity);
}

void show_healthbar(float current_health, float max_health)
{
    if (max_health <= 0)
        return;

    
    float health_percentage = current_health / max_health;

    
    if (health_percentage < 0)
        health_percentage = 0;

    if (health_percentage > 1)
        health_percentage = 1;

    
    int filled = (int)(health_percentage * HEALTHBAR_LENGTH);

    printf("[");

    for (int i = 0; i < HEALTHBAR_LENGTH; i++) {
        if (i < filled)
            printf("#");
        else
            printf("-");
    }

    printf("]");
}

