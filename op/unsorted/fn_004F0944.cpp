#include <stdlib.h>

#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004f0921
void fn_004f0921()
{
    atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name other units use).
// FUNCTION: STARFLEETOP 0x004f0932
tMatrix gMatrix_00933ab0;

// FUNCTION: STARFLEETOP 0x004f0944
float fn_004f0944(float value)
{
    return value / 255.0f;
}

// HYPOTHESIS: a global byte flag; its type and name are unknown.
extern char g_00933af4;

// FUNCTION: STARFLEETOP 0x004f094f
void fn_004f094f()
{
    if (g_00933af4 != 1) {
        g_00933af4 = 1;
    }
}
