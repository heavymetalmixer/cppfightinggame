#ifndef CPPFG_COLLISION_SYSTEM_H
#define CPPFG_COLLISION_SYSTEM_H

#include "utils/math.h"
#include "component.h"
#include "character_data.h"
#include "game_simulation.h"

void collision_system(Game_State* const game_state);

void testing_hitbox_overlapping(void);

#endif // CPPFG_COLLISION_SYSTEM_H
