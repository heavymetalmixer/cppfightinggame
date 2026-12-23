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


void test_register_a_combat_state(void)
{
    Combat_State_Registery registry;
    Combat_State_Callbacks test_state = { 0 };
    state_machine_register_common_state(&registry, COMBAT_STATE_ID_STANDING, &test_state);

    HDSA_BASIC_ASSERT(((!registry.combat_states[0].on_start) && (!registry.combat_states[0].on_update) && (!registry.combat_states[0].on_end)), "One of the callbacks in registry.combat_states[0] isn't null.\n");
}
