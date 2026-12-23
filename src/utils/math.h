#ifndef CPPFG_MATH_H
#define CPPFG_MATH_H

#include <stdint.h>

typedef struct Int_Vector2D
{
    int32_t x;
    int32_t y;
} Int_Vector2D;

Int_Vector2D math_int_vector2d_add(const Int_Vector2D* const self, const Int_Vector2D* const other);

#endif // CPPFG_MATH_H
