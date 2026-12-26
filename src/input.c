#include "input.h"


// Reset inputs back to their default values
void input_reset(Input_Command* const self)
{
    *self = (Input_Command) { 0 };
}
