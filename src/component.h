#ifndef CPPFG_COMPONENT_H
#define CPPFG_COMPONENT_H

#include "utils/math.h"

typedef struct Physics_Component
{
    Int_Vector2D position;
    Int_Vector2D velocity;
    Int_Vector2D acceleration;
} Physics_Component;


typedef struct Hit_Event
{
    ptrdiff_t attacker;
    ptrdiff_t defender;
} Hit_Event;


#define MAX_HIT_EVENTS_PER_ENTITY 20ll

typedef struct Hit_Event_Component
{
    Hit_Event events[MAX_HIT_EVENTS_PER_ENTITY];
    ptrdiff_t event_num;
} Hit_Event_Component;


#endif // CPPFG_COMPONENT_H
