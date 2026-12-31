#ifndef CPPFG_GAME_H
#define CPPFG_GAME_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "hdsa.h"
#include "raylib.h"
#include "utils/math.h"
#include "character_data.h"
#include "game_simulation.h"
#include "action_states/state_machine.h"
#include "action_states/common_states.h"

void cppfg_game_loop(void);

#endif // CPPFG_GAME_H
