#include "common_states.h"


void common_state_standing_on_start(Combat_State_Context* const context)
{
    printf("Call from common_state_standing_on_start()\n");
}

void common_state_standing_on_update(Combat_State_Context* const context)
{
    // Stop character from moving on standing
    if (context->physics_component)
    {
        context->physics_component->velocity.x = 0;
    }

    if (context->input_command.right)
    {
        context->transition = true;
        context->next_state = COMBAT_STATE_ID_WALKING_FORWARD;
    }
}

void common_state_standing_on_end(Combat_State_Context* const context)
{
    printf("Call from common_state_standing_on_end()\n");
}


void common_state_crouching_on_start(Combat_State_Context* const context)
{
    printf("Call from common_state_crouching_on_start()\n");
}

void common_state_crouching_on_update(Combat_State_Context* const context)
{
    printf("Call from common_state_crouching_on_update()\n");
}

void common_state_crouching_on_end(Combat_State_Context* const context)
{
    printf("Call from common_state_crouching_on_end()\n");
}


void common_state_walking_forward_on_start(Combat_State_Context* const context)
{
    printf("Call from common_state_walking_forward_on_start()\n");
}

void common_state_walking_forward_on_update(Combat_State_Context* const context)
{
    printf("Call from common_state_walking_forward_on_update()\n");

    // Move the character right when the player presses the "right button" on the controller
    if (context->physics_component)
    {
        context->physics_component->velocity.x = 2000;
    }

    if (!context->input_command.right)
    {
        context->transition = true;
        context->next_state = COMBAT_STATE_ID_STANDING;
    }
}

void common_state_walking_forward_on_end(Combat_State_Context* const context)
{
    printf("Call from common_state_walking_forward_on_end()\n");
}
