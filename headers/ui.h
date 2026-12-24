#ifndef UI_H
#define UI_H

#include "entity.h"
#include "level.h"

typedef struct {
    char *name;
    void (*function)(void);
} Option;

void show_main_menu(Option *main_menu_options);

void show_enemy(ClassEnemy class_data);
void show_hero(ClassHero class_data);
void show_item(Item item);
void show_logo();
void show_healthbar(float max_health, float current_health);
void show_level(Level level);
void show_inventory(const Hero *hero);
void show_healthbar(float current_health, float max_health);

void clear();

#endif