#include "unsorted/tShieldSystem.h"
#include "unsorted/tShieldGroup.h"

// FUNCTION: STARFLEETOP 0x0043fa24
bool tShieldSystem::vfunction108()
{
    return field_81;
}

// FUNCTION: STARFLEETOP 0x0043fa2b
bool tShieldSystem::vfunction109()
{
    // HYPOTHESIS: field_28 holds the owning tShieldGroup.
    tShieldGroup* group = (tShieldGroup*)field_28;
    if (group && group->vfunction64())
        return field_45;
    return false;
}
