#ifndef CPPFG_INPUT_H
#define CPPFG_INPUT_H

#include <stdbool.h>

typedef struct Input_Command
{
    bool up;
    bool down;
    bool left;
    bool right;
    bool attack;
} Input_Command;

// Reset inputs back to their default values
void input_reset(Input_Command* const self);

#endif // CPPFG_INPUT_H
