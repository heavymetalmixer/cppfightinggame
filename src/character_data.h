#ifndef CPPFG_CHARACTER_DATA_H
#define CPPFG_CHARACTER_DATA_H


#include <stdint.h>
#include <stdio.h>

#include <dynamic_array.h>

typedef struct Character_Properties
{
    int32_t max_health;
} Character_Properties;


typedef struct Hitbox
{
    int32_t top;
    int32_t left;
    int32_t width;
    int32_t height;
} Hitbox;


typedef struct Hitbox_Group
{
    int32_t start_frame;
    int32_t duration;
    hdsa_Dynamic_Array hitboxes; // Array of Hitbox structs
} Hitbox_Group;


typedef struct Action_Properties
{
    int32_t duration;
} Action_Properties;


void testing_resizable_array(void);


#endif // CPPFG_CHARACTER_DATA_H
