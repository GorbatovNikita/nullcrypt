#include "level.h"
#include "error.h"
#include "util.h"

#include <stdlib.h>
#include <string.h>




GameMode* get_game_mode(int difficulty, char *title)
{
    if (title == NULL || difficulty < 0 || strlen(title) > 10)
        return NULL;

    GameMode *mode = malloc(sizeof(GameMode));

    if (mode == NULL)
        return NULL;

    int length = (difficulty + 1) * 4;
    int clear = 4;
    int encounters = (length - 4) / 4 * 3;
    int treasures = (length - 4) / 4;

    strcpy(mode->title, title);

    mode->diffuculty = difficulty;
    mode->length = length;
    mode->clear_rooms_quantity = clear;
    mode->encounters_quantity = encounters;
    mode->treasures_quantity = treasures;
    mode->multiplier = 0.5f * difficulty;

    return mode;
}

int *_get_levelmap_data(GameMode difficulty)
{
    int length = difficulty.clear_rooms_quantity
               + difficulty.encounters_quantity
               + difficulty.treasures_quantity;

    if (length <= 0)
        return NULL;

    int *levelmap_data = malloc(sizeof(int) * length);

    if (levelmap_data == NULL)
        return NULL;


    for(int enc_idx = 0; enc_idx < difficulty.encounters_quantity; enc_idx ++)
    {
        levelmap_data[enc_idx] = ENCOUNTER;
    }
    for(int trs_idx = difficulty.encounters_quantity; trs_idx < (difficulty.treasures_quantity + difficulty.encounters_quantity); trs_idx ++)
    {
        levelmap_data[trs_idx] = TREASURE;
    }
    for(int clear_idx = difficulty.encounters_quantity + difficulty.treasures_quantity; clear_idx < length; clear_idx++)
    {
        levelmap_data[clear_idx] = CLEAR;
    }

    shuffle(levelmap_data, length);

    return levelmap_data;
}

Level* get_map(GameMode *difficulty)
{
    if (difficulty == NULL || difficulty->length <= 0)
        return NULL;

    int length = difficulty->length;
    int *levelmap_data = _get_levelmap_data(*difficulty);

    if (levelmap_data == NULL)
        return NULL;

    Level *start_node = NULL;
    Level **current_node = &start_node;

    for (int i = 0; i < length; i++)
    {
        Level *new_node = calloc(1, sizeof(Level));

        if (new_node == NULL)
        {
            while (start_node != NULL)
            {
                Level *next = start_node->next_level;
                free(start_node);
                start_node = next;
            }

            free(levelmap_data);
            return NULL;
        }

        new_node->type = levelmap_data[i];

        *current_node = new_node;
        current_node = &new_node->next_level;
    }

    free(levelmap_data);

    return start_node;
}