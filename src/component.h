#ifndef CPPFG_COMPONENT_H
#define CPPFG_COMPONENT_H

#include "utils/math.h"

typedef struct Physics_Component
{
    Int_Vector2D position;
    Int_Vector2D velocity;
    Int_Vector2D acceleration;
} Physics_Component;

#endif // CPPFG_COMPONENT_H
