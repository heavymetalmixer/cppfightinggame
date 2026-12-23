#include "common_states.h"


void common_state_standing_on_start(Common_State_Standing* const self)
{
    printf("Call from common_state_standing_on_start()\n");
}

void common_state_standing_on_update(Common_State_Standing* const self)
{
    printf("Call from common_state_standing_on_update()\n");
}

void common_state_standing_on_end(Common_State_Standing* const self)
{
    printf("Call from common_state_standing_on_end()\n");
}


void common_state_crouching_on_start(Common_State_Crouching* const self)
{
    printf("Call from common_state_crouching_on_start()\n");
}

void common_state_crouching_on_update(Common_State_Crouching* const self)
{
    printf("Call from common_state_crouching_on_update()\n");
}

void common_state_crouching_on_end(Common_State_Crouching* const self)
{
    printf("Call from common_state_crouching_on_end()\n");
}
