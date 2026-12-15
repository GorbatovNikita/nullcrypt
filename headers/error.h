#ifndef ERROR_H
#define ERROR_H

typedef enum
{
    // Game/Levels errors
    ERROR_BAD_DIFFICULTY = 2,
    ERROR_BAD_LEVEL_LENGHT,
    ERROR_BAD_LEVELMAP_DATA,
    ERROR_BAD_GAMEMODE_TITLE,

    // Hero/Enemy errors
    ERROR_BAD_HERO_LEVEL_DATA,
    ERROR_BAD_HERO_NAME_DATA,
    ERROR_BAD_CLASS_DATA,

    // Json/Files errors
    ERROR_BAD_FILENAME,
    ERROR_EMPTY_CONTEXT,
    
}ErrorCode;

#endif