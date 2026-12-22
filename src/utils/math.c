#include "math.h"

Int_Vector2D int_vector2d_add(Int_Vector2D* self, Int_Vector2D* other)
{
    return (Int_Vector2D) { .x = self->x + other->x, .y = self->y + other->y };
}
