#ifndef CPPFG_CHARACTER_DATA_H
#define CPPFG_CHARACTER_DATA_H


#include <stdint.h>
#include <stdio.h>

#include <dynamic_array.h>


typedef struct Hitbox
{
    int32_t top;
    int32_t left;
    int32_t bottom;
    int32_t right;
}   Hitbox;


typedef struct Hitbox_Group
{
    int32_t start_frame;
    int32_t duration;
    hdsa_Dynamic_Array hitboxes; // Dynamic array of Hitbox
} Hitbox_Group;


typedef struct Action_Properties
{
    int32_t duration;
    hdsa_Dynamic_Array hitbox_groups; // Dynamic array of Hitbox_Group
} Action_Properties;


typedef struct Character_Properties
{
    int32_t max_health;
    hdsa_Dynamic_Array actions; // Dynamic array of Action_Properties
} Character_Properties;


void testing_resizable_array(void);


#endif // CPPFG_CHARACTER_DATA_H
