#ifndef CPPFG_MATH_H
#define CPPFG_MATH_H

#include <stdint.h>

typedef struct Int_Vector2D
{
    int32_t x;
    int32_t y;
} Int_Vector2D;

Int_Vector2D int_vector2d_add(Int_Vector2D* self, Int_Vector2D* other);

#endif // CPPFG_MATH_H
