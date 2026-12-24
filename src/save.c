#include "save.h"
#include "constant.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t item_count;
    uint32_t map_length;
} SaveHeader;

typedef struct {
    char title[100];
    int32_t tier_type;
    float agility;
    float strength;
    float health;
} SavedItem;



static int is_valid_name(const char *name)
{
    if (name == NULL || name[0] == '\0')
        return 0;

    for (int i = 0; name[i] != '\0'; i++) {
        char c = name[i];

        if (!((c >= 'a' && c <= 'z') ||
              (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') ||
              c == '_' || c == '-'))
            return 0;
    }

    return 1;
}



static int create_save_directory(void)
{
    if (mkdir(SAVE_DIRECTORY, 0755) == 0)
        return 1;

    return errno == EEXIST;
}



static int get_save_path(
    const char *hero_name,
    char *path,
    size_t path_size)
{
    if (!is_valid_name(hero_name))
        return 0;

    int result = snprintf(
        path,
        path_size,
        SAVE_DIRECTORY "/%s" SAVE_EXTENSION,
        hero_name
    );

    return result >= 0 && (size_t)result < path_size;
}



int save_game(
    const GameMode *game_mode,
    const Hero *hero,
    int current_level,
    const Level *map
)
{
    if (game_mode == NULL || hero == NULL || map == NULL)
        return 0;

    if (!is_valid_name(hero->name))
        return 0;

    if (hero->item_count < 0 ||
        hero->item_count > hero->load_capacity)
        return 0;

    if (hero->item_count > 0 && hero->item_list == NULL)
        return 0;

    if (!create_save_directory())
        return 0;

    char path[256];

    if (!get_save_path(hero->name, path, sizeof(path)))
        return 0;

    FILE *file = fopen(path, "wb");

    if (file == NULL)
        return 0;

    uint32_t map_length = 0;

    for (const Level *node = map; node != NULL; node = node->next_level)
    {
        if (node->type < CLEAR || node->type > TREASURE)
            return 0;

        map_length++;
    }

    if (map_length != (uint32_t)game_mode->length)
        return 0;

    SaveHeader header = {
        SAVE_MAGIC,
        SAVE_VERSION,
        (uint32_t)hero->item_count,
        map_length
    };

    int success = 1;

    
    success &= fwrite(&header, sizeof(header), 1, file) == 1;

    for (const Level *node = map; success && node != NULL;
        node = node->next_level)
    {
        int32_t room_type = node->type;

        success &= fwrite(
            &room_type,
            sizeof(room_type),
            1,
            file
        ) == 1;
    }

    success &= fwrite(&current_level, sizeof(int), 1, file) == 1;

    
    success &= fwrite(game_mode, sizeof(GameMode), 1, file) == 1;

    
    success &= fwrite(&hero->class_data,
                      sizeof(ClassData), 1, file) == 1;

    success &= fwrite(
        &hero->max_health,
        sizeof(float),
        1,
        file
    ) == 1;

    success &= fwrite(hero->name,
                      sizeof(hero->name), 1, file) == 1;

    success &= fwrite(&hero->level,
                      sizeof(int), 1, file) == 1;

    success &= fwrite(&hero->experience,
                      sizeof(int), 1, file) == 1;

    success &= fwrite(&hero->load_capacity,
                      sizeof(int), 1, file) == 1;

    
    
for (int i = 0; success && i < hero->item_count; i++)
{
    const Item *item = &hero->item_list[i];

    if (item->tier.type < COMMON ||
        item->tier.type > LEGENDARY)
    {
        success = 0;
        break;
    }

    SavedItem saved_item = {0};

    snprintf(saved_item.title,
             sizeof(saved_item.title),
             "%s", item->title);

    saved_item.tier_type = item->tier.type;
    saved_item.agility = item->agility;
    saved_item.strength = item->strength;
    saved_item.health = item->health;

    success &= fwrite(
        &saved_item,
        sizeof(SavedItem),
        1,
        file
    ) == 1;
}

    if (fclose(file) != 0)
        success = 0;

    return success;
}



int load_game(
    const char *hero_name,
    GameMode *game_mode,
    Hero *hero,
    Level **map,
    int *current_level
)
{
    if (game_mode == NULL || hero == NULL || map == NULL || current_level == NULL)
        return 0;

    char path[256];

    if (!get_save_path(hero_name, path, sizeof(path)))
        return 0;

    FILE *file = fopen(path, "rb");

    if (file == NULL)
        return 0;

    SaveHeader header;

    if (fread(&header, sizeof(header), 1, file) != 1) {
        fclose(file);
        return 0;
    }

    
    if (header.magic != SAVE_MAGIC ||
        header.version != SAVE_VERSION ||
        header.item_count > 1000 ||
        header.map_length == 0 ||
        header.map_length > 1000)
    {
        fclose(file);
        return 0;
    }

    Level *temp_map = NULL;
Level **tail = &temp_map;

int success = 1;

for (uint32_t i = 0; success && i < header.map_length; i++)
{
    int32_t room_type;

    if (fread(&room_type, sizeof(room_type), 1, file) != 1 ||
        room_type < CLEAR || room_type > TREASURE)
    {
        success = 0;
        break;
    }

    Level *node = calloc(1, sizeof(Level));

    if (node == NULL)
        {
            success = 0;
            break;
        }

        node->type = (LevelType)room_type;

        *tail = node;
        tail = &node->next_level;
    }

    int temp_current_level;

    if (fread(&temp_current_level, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }

    GameMode temp_game_mode;
    Hero temp_hero = {0};

    
    success &= fread(
        &temp_game_mode,
        sizeof(GameMode),
        1,
        file
    ) == 1;

    
    success &= fread(
        &temp_hero.class_data,
        sizeof(ClassData),
        1,
        file
    ) == 1;

    success &= fread(
        &temp_hero.max_health,
        sizeof(float),
        1,
        file
    ) == 1;

    success &= fread(
        temp_hero.name,
        sizeof(temp_hero.name),
        1,
        file
    ) == 1;

    success &= fread(
        &temp_hero.level,
        sizeof(int),
        1,
        file
    ) == 1;

    success &= fread(
        &temp_hero.experience,
        sizeof(int),
        1,
        file
    ) == 1;

    success &= fread(
        &temp_hero.load_capacity,
        sizeof(int),
        1,
        file
    ) == 1;

    temp_hero.item_count = (int)header.item_count;

    if (success &&
        (temp_game_mode.length != (int)header.map_length ||
        temp_current_level < 1 ||
        temp_current_level > (int)header.map_length))
    {
        success = 0;
    }

    if (success &&
    (temp_hero.level < 1 ||
     temp_hero.experience < 0 ||
     temp_hero.load_capacity < 0 ||
     temp_hero.load_capacity > 1000 ||
     temp_hero.item_count > temp_hero.load_capacity ||
     temp_hero.max_health <= 0 ||
     temp_hero.class_data.health < 0 ||
     temp_hero.class_data.health > temp_hero.max_health))
    {
        success = 0;
    }

    
    if (success && temp_hero.item_count > 0) {
        temp_hero.item_list = malloc(
            sizeof(Item) * temp_hero.item_count
        );

        if (temp_hero.item_list == NULL) {
            success = 0;
        }
    }

    
    
    Tier *tiers = NULL;

    if (success && temp_hero.item_count > 0)
    {
        tiers = get_tier_list();

        if (tiers == NULL)
            success = 0;
    }

    for (int i = 0; success && i < temp_hero.item_count; i++)
    {
        SavedItem saved_item = {0};

        if (fread(&saved_item, sizeof(SavedItem), 1, file) != 1)
        {
            success = 0;
            break;
        }

        if (saved_item.tier_type < COMMON ||
            saved_item.tier_type > LEGENDARY)
        {
            success = 0;
            break;
        }

        Item *item = &temp_hero.item_list[i];

        memcpy(item->title, saved_item.title, sizeof(item->title));
        item->title[sizeof(item->title) - 1] = '\0';

        item->tier = tiers[saved_item.tier_type];

        item->agility = saved_item.agility;
        item->strength = saved_item.strength;
        item->health = saved_item.health;
    }

    free(tiers);

    fclose(file);

    if (!success)
    {
        free(temp_hero.item_list);

        while (temp_map != NULL)
        {
            Level *next = temp_map->next_level;
            free(temp_map);
            temp_map = next;
        }

        return 0;
    }

    free(hero->item_list);

    *game_mode = temp_game_mode;
    *hero = temp_hero;
    *map = temp_map;
    *current_level = temp_current_level;

    return 1;
}



char **get_save_list(size_t *count)
{
    if (count == NULL)
        return NULL;

    *count = 0;

    DIR *dir = opendir(SAVE_DIRECTORY);

    if (dir == NULL)
        return NULL;

    char **list = NULL;
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {

        size_t name_length = strlen(entry->d_name);
        size_t ext_length = strlen(SAVE_EXTENSION);

        if (name_length <= ext_length)
            continue;

        if (strcmp(
            entry->d_name + name_length - ext_length,
            SAVE_EXTENSION
        ) != 0)
            continue;

        
        size_t hero_name_length = name_length - ext_length;

        char *hero_name = malloc(hero_name_length + 1);

        if (hero_name == NULL)
            break;

        memcpy(hero_name, entry->d_name, hero_name_length);
        hero_name[hero_name_length] = '\0';

        char **new_list = realloc(
            list,
            sizeof(char *) * (*count + 1)
        );

        if (new_list == NULL) {
            free(hero_name);
            break;
        }

        list = new_list;
        list[*count] = hero_name;

        (*count)++;
    }

    closedir(dir);

    return list;
}



void free_save_list(char **list, size_t count)
{
    if (list == NULL)
        return;

    for (size_t i = 0; i < count; i++)
        free(list[i]);

    free(list);
}