# include "state_machine.h"


void state_machine_on_start(void)
{
    // When starting the state
}

void state_machine_on_update(void)
{
    // On every frame
}

void state_machine_on_end(void)
{
    // When ending the state
}


void state_machine_register_common_state(Combat_State_Registery* const self, Combat_State_ID state_id, const Combat_State_Callbacks* const state_callbacks)
{
    // TODO: HDSA_BASIC_ASSERT((state_id <= last_common_state_id), "\n");
    self->combat_states[state_id] = *state_callbacks;
}



typedef struct Test_Context
{
    Combat_State_Context base;
    bool test_var;
} Test_Context;

void test_on_update(void* state, Combat_State_Context* const context)
{
    printf("Called from test_update()\n");
    // context-> = true;
}


void state_machine_update_state_machine(Combat_State_Machine_Processor* const self, void* const state)
{
    Combat_State_Callbacks* state_callbacks = &self->registery.combat_states[self->current_state]; // previous called "state"

    if (self->context)
    {
        Combat_State_Context* context = self->context;

        if (state_callbacks->on_update)
        {
            state_callbacks->on_update(state, context);
        }
        else
        {
            printf("state_callbacks->on_update is null so the on_update of the previous state cannot be called.\n");
            exit(1);
        }

        // Perform a state transtiion when requested
        if (context->transition)
        {
            // Call the on_end() function on the previous state to do any cleanup required
            if (state_callbacks->on_end)
            {
                state_callbacks->on_end(state, context);
            }
            else
            {
                printf("state_callbacks->on_end is null so the on_end of the previous cannot be called.\n");
                exit(1);
            }

            // Call the on_start() function on the next state to do any setup required
            Combat_State_Callbacks* next_state_callbacks = &self->registery.combat_states[context->next_state];

            if (next_state_callbacks->on_start)
            {
                next_state_callbacks->on_start(state, context);
            }
            else
            {
                printf("state_callbacks->on_start is null so the on_start of the next state cannot be called.\n");
                exit(1);
            }

            // Make sure the transition ins't performed more than once
            context->transition = false;

            // Make the next state from context the current one on the processor
            self->current_state = context->next_state;
        }
    }
}


void test_register_a_combat_state(void)
{
    Combat_State_Registery registry;
    Combat_State_Callbacks test_state = { 0 };
    state_machine_register_common_state(&registry, COMBAT_STATE_ID_STANDING, &test_state);

    HDSA_BASIC_ASSERT(((!registry.combat_states[0].on_start) && (!registry.combat_states[0].on_update) && (!registry.combat_states[0].on_end)), "One of the callbacks in registry.combat_states[0] isn't null.\n");
}

void test_running_a_state_update_on_a_state_machine_processor(void)
{
    Test_Context context = { 0 };
    Combat_State_Machine_Processor processor = { .context = &context.base };
    Combat_State_Callbacks test_state = { .on_update = &test_on_update };

    state_machine_register_common_state(&processor.registery, COMBAT_STATE_ID_STANDING, &test_state);
    state_machine_update_state_machine(&processor, (void*)&context);
}


typedef struct Dummy
{
    int dummy_int;
} Dummy;

// Test for transitioning from one common state to another
void dummy_standing_on_update(void* const self, Combat_State_Context* const context)
{
    printf("Called from dummy_standing_on_update()\n");
    Dummy* d = (Dummy*)self;

    context->transition = true;
    context->next_state = COMBAT_STATE_ID_JUMP;
}

void dummy_standing_on_end(void* const self, Combat_State_Context* const context)
{
    printf("Called from dummy_standing_on_end()\n");
    Dummy* d = (Dummy*)self;
}

void dummy_jumping_on_start(void* const self, Combat_State_Context* const context)
{
    printf("Called from dummy_jumping_on_start()\n");
    Dummy* d = (Dummy*)self;
}


void test_transitioning_the_state_machine_from_1_state_to_another(void)
{
    Dummy dummy = { 0 };
    Combat_State_Context base_context = { .transition = false, .next_state = COMBAT_STATE_ID_STANDING };
    Test_Context context = { .base = base_context, .test_var = true };
    Combat_State_Machine_Processor processor = { .context = &context.base };
    Combat_State_Callbacks standing_callbacks = { .on_update = &dummy_standing_on_update, .on_end = &dummy_standing_on_end };
    Combat_State_Callbacks jumping_callbacks = { .on_start = &dummy_jumping_on_start };

    state_machine_register_common_state(&processor.registery, COMBAT_STATE_ID_STANDING, &standing_callbacks);
    state_machine_register_common_state(&processor.registery, COMBAT_STATE_ID_JUMP, &jumping_callbacks);
    state_machine_update_state_machine(&processor, (void*)&dummy);

    HDSA_BASIC_ASSERT((!context.base.transition), "The state transition flag is still true after the transition is done.");
    HDSA_BASIC_ASSERT((processor.current_state == COMBAT_STATE_ID_JUMP), "The processor's current state isn't JUMP.");
    HDSA_BASIC_ASSERT((!context.base.transition), "The dummy_standing_on_end function was not called.");
}
