
#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "entity.h"
#include "item.h"
#include "level.h"
#include "ui.h"
#include "util.h"
#include "constant.h"
#include "save.h"


static int read_choice(const char *message, int min, int max)
{
    char input[32];

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        char *end;
        errno = 0;
        long value = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
            end++;

        if (errno == ERANGE || end == input ||
            *end != '\0' || value < min || value > max)
        {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        return (int)value;
    }
}


static int read_hero_name(char *name, size_t size)
{
    while (1)
    {
        printf("Enter hero name (1-10 characters): ");

        if (fgets(name, size, stdin) == NULL)
            continue;

        name[strcspn(name, "\n")] = '\0';

        if (strlen(name) == 0 || strlen(name) > 10)
        {
            printf("Invalid name. Try again.\n");
            continue;
        }

        int valid = 1;

        for (int i = 0; name[i] != '\0'; i++)
        {
            char c = name[i];

            if (!((c >= 'a' && c <= 'z') ||
                  (c >= 'A' && c <= 'Z') ||
                  (c >= '0' && c <= '9') ||
                  c == '_' || c == '-'))
            {
                valid = 0;
                break;
            }
        }

        if (!valid)
        {
            printf("Use English letters, digits, _ or -.\n");
            continue;
        }

        return 1;
    }
}

static void free_map(Level *map)
{
    while (map != NULL)
    {
        Level *next = map->next_level;
        free(map);
        map = next;
    }
}
static const char *enemy_names[] = {
    "Orc",
    "Goblin",
    "Dragon",
    "Slime"
};


static Enemy create_enemy(
    ClassData *enemy_classes,
    GameMode *mode,
    int room_number
)
{
    Enemy enemy = {0};

    int enemy_class = rand() % ENEMY_CLASS_AMOUNT;

    enemy.class_data = enemy_classes[enemy_class];

    snprintf(
        enemy.name,
        sizeof(enemy.name),
        "%s",
        enemy_names[enemy_class]
    );

    enemy.level = 1 + (room_number - 1) / 4;

    float difficulty_multiplier =
    0.7f + mode->multiplier * 0.3f;

    float progression_multiplier =
        1.0f + (enemy.level - 1) * 0.15f;

    float multiplier =
        difficulty_multiplier * progression_multiplier;

    enemy.class_data.strength *= multiplier;
    enemy.class_data.agility *= multiplier;
    enemy.class_data.health *= multiplier;

    return enemy;
}

static float get_total_max_health(const Hero *hero)
{
    if (hero == NULL)
        return 0;

    return hero->max_health;
}

static float restore_health(Hero *hero, float amount)
{
    float max_health = get_total_max_health(hero);

    if (hero == NULL || max_health <= 0)
        return 0;

    float old_health = hero->class_data.health;

    hero->class_data.health += amount;

    if (hero->class_data.health > max_health)
        hero->class_data.health = max_health;

    return hero->class_data.health - old_health;
}

static float get_total_strength(const Hero *hero)
{
    float strength = hero->class_data.strength;

    for (int i = 0; i < hero->item_count; i++)
        strength += hero->item_list[i].strength;

    return strength;
}

static float get_total_agility(const Hero *hero)
{
    float agility = hero->class_data.agility;

    for (int i = 0; i < hero->item_count; i++)
        agility += hero->item_list[i].agility;

    return agility;
}


static void level_up(Hero *hero)
{
    while (hero->experience >= 30 * hero->level)
    {
        int required_experience = 30 * hero->level;

        hero->experience -= required_experience;
        hero->level++;

        printf("\n========== LEVEL UP! ==========\n");
        printf("Congratulations! You reached level %d!\n",
               hero->level);

        int points = 2;

        while (points > 0)
        {
            printf("\nAvailable stat points: %d\n", points);
            printf("1. Strength (+1)\n");
            printf("2. Agility (+1)\n");
            printf("3. Health (+5 max HP)\n");

            int choice = read_choice("Choose a stat: ", 1, 3);

            switch (choice)
            {
                case 1:
                    hero->class_data.strength += 1;
                    printf("Strength increased!\n");
                    break;

                case 2:
                    hero->class_data.agility += 1;
                    printf("Agility increased!\n");
                    break;

                case 3:
                    hero->max_health += 5;
                    printf("Maximum health increased!\n");
                    break;
            }

            points--;
        }

        hero->class_data.health = hero->max_health;

        printf("\nYour health has been fully restored!\n");
        printf("HP: %.1f / %.1f\n",
               hero->class_data.health,
               hero->max_health);
    }

    printf("\nCurrent level: %d\n", hero->level);
    printf("Remaining experience: %d\n", hero->experience);
}


static int handle_encounter(
    Hero *hero,
    Enemy *enemy,
    float hero_max_health
)
{
    printf("\n========== ENCOUNTER ==========\n");
    printf("A %s appears!\n", enemy->name);

    float enemy_max_health = enemy->class_data.health;

    while (hero->class_data.health > 0 &&
           enemy->class_data.health > 0)
    {
        printf("\n-----------------------------\n");

        printf("%s HP: ", hero->name);
        show_healthbar(hero->class_data.health, hero_max_health);
        printf(" %.1f / %.1f\n",
               hero->class_data.health,
               hero_max_health);

        printf("%s HP: ", enemy->name);
        show_healthbar(enemy->class_data.health, enemy_max_health);
        printf(" %.1f / %.1f\n",
               enemy->class_data.health,
               enemy_max_health);

        printf("\nChoose your action:\n");
        printf("1. Attack\n");
        printf("2. Try to escape\n");
        printf("3. Inspect enemy\n");
        printf("4. Show inventory\n");

        int choice = read_choice("Your choice: ", 1, 4);

        if (choice == 3)
        {
            printf("\nEnemy: %s\n", enemy->name);
            printf("Strength: %.1f\n", enemy->class_data.strength);
            printf("Agility: %.1f\n", enemy->class_data.agility);
            printf("Health: %.1f / %.1f\n",
                   enemy->class_data.health,
                   enemy_max_health);

            continue;
        }

        if (choice == 4)
        {
            show_inventory(hero);
            continue;
        }

        if (choice == 2)
        {
            float hero_agility = get_total_agility(hero);
            float enemy_agility = enemy->class_data.agility;

            int escape_chance = 50 +
                (int)(5 * (hero_agility - enemy_agility));

            if (escape_chance < 10)
                escape_chance = 10;

            if (escape_chance > 90)
                escape_chance = 90;

            int roll = rand() % 100 + 1;

            printf("\nEscape chance: %d%%\n", escape_chance);

            if (roll <= escape_chance)
            {
                float escape_damage = hero_max_health * 0.15f;

                printf("You escaped successfully!\n");
                printf("You lost %.1f HP while escaping.\n",
                       escape_damage);

                attack(
                    &hero->class_data.health,
                    (int)escape_damage
                );

                if (hero->class_data.health <= 0)
                {
                    printf("You died while escaping...\n");
                    return 0;
                }

                return 2;
            }

            printf("Escape failed!\n");
        }
        else
        {
            int hero_dice = roll_dice();

            ClassData hero_attack_data = hero->class_data;
            hero_attack_data.strength = get_total_strength(hero);

            int hero_damage = (int)get_damage(
                hero_attack_data,
                hero_dice
            );

            if (hero_damage < 1)
                hero_damage = 1;

            printf("\nYou rolled %d and dealt %d damage!\n",
                   hero_dice,
                   hero_damage);

            attack(&enemy->class_data.health, hero_damage);

            if (enemy->class_data.health <= 0)
                break;
        }

        int enemy_dice = roll_dice();

        int enemy_damage = (int)get_damage(
            enemy->class_data,
            enemy_dice
        );

        if (enemy_damage < 1)
            enemy_damage = 1;

        printf("%s rolled %d and dealt %d damage!\n",
               enemy->name,
               enemy_dice,
               enemy_damage);

        attack(&hero->class_data.health, enemy_damage);
    }

    if (hero->class_data.health <= 0)
    {
        printf("\nYou have been defeated...\n");
        return 0;
    }

    printf("\nYou defeated %s!\n", enemy->name);

    int experience_reward = 10 * enemy->level;

    hero->experience += experience_reward;

    printf("You received %d experience!\n", experience_reward);
    printf("Total experience: %d\n", hero->experience);

    level_up(hero);

    return 1;
}


static void handle_treasure(
    Hero *hero,
    Enchantment *enchantments,
    ItemClass *item_classes,
    Tier *tiers
)
{
    printf("\n========== TREASURE ==========\n");

    Item *treasure = get_random_item(
        enchantments,
        item_classes,
        tiers
    );

    if (treasure == NULL)
    {
        printf("Failed to generate treasure.\n");
        return;
    }

    printf("\nYou found: %s\n", treasure->title);
    printf("Strength: %.1f\n", treasure->strength);
    printf("Agility:  %.1f\n", treasure->agility);
    printf("Health:   %.1f\n", treasure->health);

    if (hero->item_count < hero->load_capacity)
    {
        printf("\n1. Take item\n");
        printf("2. Leave item\n");

        int choice = read_choice("Your choice: ", 1, 2);

        if (choice == 1)
        {
            if (add_item(hero, *treasure))
                printf("Item added to inventory!\n");
            else
                printf("Could not add item.\n");
        }
        else
        {
            printf("You left the treasure.\n");
        }
    }
    else
    {
        printf("\nYour inventory is full!\n");

        show_inventory(hero);

        printf("\nChoose an item to replace:\n");
        printf("0. Keep everything (leave treasure)\n");

        for (int i = 0; i < hero->item_count; i++)
        {
            printf("%d. %s\n", i + 1, hero->item_list[i].title);
        }

        int choice = read_choice(
            "Your choice: ",
            0,
            hero->item_count
        );

        if (choice == 0)
        {
            printf("You left the treasure.\n");
        }
        else
        {
            int index = choice - 1;

            printf("You dropped: %s\n",
                   hero->item_list[index].title);

            float health_difference = treasure->health - hero->item_list[index].health;

            hero->item_list[index] = *treasure;

            hero->max_health += health_difference;

            if (hero->class_data.health > hero->max_health)
                hero->class_data.health = hero->max_health;

            printf("You took: %s\n", treasure->title);
        }
    }

    free(treasure);
}

static int process_map(
    Level *map,
    Hero *hero,
    Enchantment *enchantments,
    ItemClass *item_classes,
    Tier *tiers,
    ClassData *enemy_classes,
    GameMode *mode,
    int start_room
)
{
    Level *current = map;
    int room_number = 1;

    while (current != NULL && room_number < start_room)
    {
        current = current->next_level;
        room_number++;
    }

    while (current != NULL)
    {
        printf("\n========== ROOM %d ==========\n", room_number);

        switch (current->type)
        {
            case CLEAR:
            {
                float healing = hero->max_health * 0.2f;

                printf("The room is empty. You can take a rest.\n");

                float restored = restore_health(hero, healing);

                printf("You restored %.1f HP!\n", restored);
                printf("Current HP: %.1f / %.1f\n",
                    hero->class_data.health,
                    hero->max_health);

                break;
            }

            case TREASURE:
                handle_treasure(
                    hero,
                    enchantments,
                    item_classes,
                    tiers
                );
                break;

            case ENCOUNTER:
            {
                Enemy enemy = create_enemy(
                    enemy_classes,
                    mode,
                    room_number
                );

                int battle_result = handle_encounter(
                    hero,
                    &enemy,
                    hero->max_health
                );

                if (battle_result == 0)
                {
                    printf("\nYour adventure has ended.\n");
                    return 0;
                }

                if (battle_result == 2)
                {
                    printf("\nYou escaped and continue your journey.\n");
                }

                break;
            }

            default:
                printf("Unknown room type.\n");
                break;
        }

        current = current->next_level;
        room_number++;

        if (current != NULL)
        {
            printf("\n1. Continue\n");
            printf("2. Save game and return to main menu\n");

            int choice = read_choice("Your choice: ", 1, 2);

            if (choice == 2)
            {
                if (save_game(mode, hero, room_number, map))
                {
                    printf("\nGame saved successfully!\n");
                    return 2;
                }

                printf("\nFailed to save game!\n");
                printf("Continuing the adventure...\n");
            }
        }
    }

    printf("\n========== END OF MAP ==========\n");
    return 1;
}

static void full_restore(Hero *hero)
{
    if (hero == NULL)
        return;

    hero->class_data.health = hero->max_health;

    printf("\nHealth fully restored!\n");
    printf("HP: %.1f / %.1f\n",
           hero->class_data.health,
           hero->max_health);
}


void start_game(void)
{
    printf("\n========== NEW GAME ==========\n\n");

    char hero_name[11];

    ClassData *enemy_classes = NULL;
    ClassData *hero_classes = NULL;
    Enchantment *enchantments = NULL;
    ItemClass *item_classes = NULL;
    Tier *tiers = NULL;

    GameMode *mode = NULL;
    Hero *hero = NULL;
    Level *map = NULL;

    read_hero_name(hero_name, sizeof(hero_name));

    printf("\nChoose hero class:\n");
    printf("1. Swordsman\n");
    printf("2. Archer\n");
    printf("3. Mage\n");

    int class_choice = read_choice("Your choice: ", 1, 3);

    printf("\nChoose difficulty:\n");
    printf("1. Easy\n");
    printf("2. Normal\n");
    printf("3. Hard\n");

    int difficulty = read_choice("Your choice: ", 1, 3);

    char *difficulty_titles[] = {
        "Easy",
        "Normal",
        "Hard"
    };

    enemy_classes = get_base_entity_classes();
    hero_classes = get_base_hero_classes();
    enchantments = get_enchantment_list();
    item_classes = get_item_class_list();
    tiers = get_tier_list();

    if (enemy_classes == NULL ||
        hero_classes == NULL ||
        enchantments == NULL ||
        item_classes == NULL ||
        tiers == NULL)
    {
        printf("Failed to initialize game data.\n");
    }
    else
    {
        mode = get_game_mode(
            difficulty,
            difficulty_titles[difficulty - 1]
        );

        if (mode == NULL)
        {
            printf("Failed to create game mode.\n");
        }
        else
        {
            hero = get_hero(
                hero_name,
                hero_classes[class_choice - 1],
                1,
                0,
                enchantments,
                item_classes,
                tiers
            );

            if (hero == NULL)
            {
                printf("Failed to create hero.\n");
            }
            else
            {
                map = get_map(mode);

                if (map == NULL)
                {
                    printf("Failed to generate map.\n");
                }
                else
                {
                    printf("\nGame initialized successfully!\n");

                    printf("Hero: %s\n", hero->name);
                    printf("Level: %d\n", hero->level);
                    printf("Class: %d\n",
                           hero->class_data.class_identifier);
                    printf("Difficulty: %s\n", mode->title);
                    printf("Rooms: %d\n", mode->length);
                    printf("Starting items: %d\n", hero->item_count);

                    int result = process_map(
                        map,
                        hero,
                        enchantments,
                        item_classes,
                        tiers,
                        enemy_classes,
                        mode,
                        1
                    );

                    if (result == 2)
                        printf("\nReturning to main menu with saved progress.\n");
                    else if (result == 1)
                        printf("\nYou completed the dungeon!\n");
                    else
                        printf("\nYour adventure has ended.\n");

                    printf("\nMap generation completed.\n");
                }
            }
        }
    }

    free_map(map);

    if (hero != NULL)
    {
        free(hero->item_list);
        free(hero);
    }

    free(mode);
    free(hero_classes);
    free(enchantments);
    free(item_classes);
    free(tiers);
    free(enemy_classes);

    printf("\nReturning to main menu...\n");
}





void load_game_menu(void)
{
    printf("\n========== LOAD GAME ==========\n");

    size_t save_count = 0;
    char **saves = get_save_list(&save_count);

    if (saves == NULL || save_count == 0)
    {
        printf("No saved games found.\n");
        free_save_list(saves, save_count);
        return;
    }

    printf("\nAvailable saves:\n");

    for (size_t i = 0; i < save_count; i++)
        printf("%zu. %s\n", i + 1, saves[i]);

    printf("0. Back to main menu\n");

    int choice = read_choice(
        "Choose a save: ",
        0,
        (int)save_count
    );

    if (choice == 0)
    {
        free_save_list(saves, save_count);
        return;
    }

    Hero hero = {0};
    GameMode mode = {0};
    Level *map = NULL;
    int current_level = 1;

    ClassData *enemy_classes = NULL;
    Enchantment *enchantments = NULL;
    ItemClass *item_classes = NULL;
    Tier *tiers = NULL;

    enemy_classes = get_base_entity_classes();
    enchantments = get_enchantment_list();
    item_classes = get_item_class_list();
    tiers = get_tier_list();

    if (enemy_classes == NULL ||
        enchantments == NULL ||
        item_classes == NULL ||
        tiers == NULL)
    {
        printf("Failed to initialize game data.\n");
    }
    else
    {
        if (!load_game(
            saves[choice - 1],
            &mode,
            &hero,
            &map,
            &current_level))
        {
            printf("Failed to load game.\n");
        }
        else
        {
            printf("\nGame loaded successfully!\n");
            printf("Hero: %s\n", hero.name);
            printf("Level: %d\n", hero.level);
            printf("Experience: %d\n", hero.experience);
            printf("Starting from room: %d\n", current_level);

            int result = process_map(
                map,
                &hero,
                enchantments,
                item_classes,
                tiers,
                enemy_classes,
                &mode,
                current_level
            );

            if (result == 1)
                printf("\nYou completed the dungeon!\n");
            else if (result == 2)
                printf("\nProgress saved. Returning to menu.\n");
            else
                printf("\nYour adventure has ended.\n");
        }
    }

    free_map(map);
    free(hero.item_list);

    free(enemy_classes);
    free(enchantments);
    free(item_classes);
    free(tiers);

    free_save_list(saves, save_count);

    printf("\nReturning to main menu...\n");
}




void leave_game(void)
{
    printf("\nGoodbye!\n");
    exit(EXIT_SUCCESS);
}
