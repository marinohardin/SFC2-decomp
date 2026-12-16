#include "unsorted/tIndividualShipSystem.h"

// FUNCTION: STARFLEETOP 0x00453263
void tIndividualShipSystem::vfunction20(int param_1, unsigned int param_2)
{
    unsigned int flags = 2;
    param_2 |= flags;
    if ((param_2 & 4) > 0) {
        flags = 6;
    }
    if (field_46) {
        vfunction22(param_1, param_2, flags);
    }
}

// FUNCTION: STARFLEETOP 0x0045328b
void tIndividualShipSystem::vfunction21(int param_1, unsigned int param_2)
{
    unsigned int flags = 1;
    if ((param_2 & 4) > 0) {
        flags = 5;
    }
    vfunction22(param_1, param_2, flags);
}
