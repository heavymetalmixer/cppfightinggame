#include "math.h"

Int_Vector2D math_int_vector2d_add(const Int_Vector2D* const self, const Int_Vector2D* const other)
{
    return (Int_Vector2D) { .x = self->x + other->x, .y = self->y + other->y };
}
