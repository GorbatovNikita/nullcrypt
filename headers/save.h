
#ifndef SAVE_H
#define SAVE_H

#include "entity.h"
#include "level.h"

#include <stddef.h>

int save_game(
    const GameMode *game_mode,
    const Hero *hero,
    int current_level,
    const Level *map
);

int load_game(
    const char *hero_name,
    GameMode *game_mode,
    Hero *hero,
    Level **map,
    int *current_level
);

char **get_save_list(size_t *count);
void free_save_list(char **list, size_t count);

#endif
