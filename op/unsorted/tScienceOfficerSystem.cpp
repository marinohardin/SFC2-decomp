// Unit:      unsorted/tScienceOfficerSystem.cpp
// Functions: 0x0043c783 to 0x0043c8c3, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tScienceOfficerSystem.h"
// The class is in unsorted/tScienceOfficerSystem.h; empty lines keep the line numbers.


















// FUNCTION: STARFLEETOP 0x0043c783
float tScienceOfficerSystem::vfunction72()
{
    if (!field_b0)
        field_3c = 0.0f;
    return field_40 = field_3c;
}

// HYPOTHESIS: the symbol table gives this address no class. It is placed on
// tScienceOfficerSystem because it follows one function of that class and precedes others.
// FUNCTION: STARFLEETOP 0x0043c798
int tScienceOfficerSystem::fn_0043c798()
{
    return field_b8;
}

// HYPOTHESIS: the symbol table gives this address no class. It sets the member that
// 0x0043c798 reads, so it is placed on tScienceOfficerSystem.
// FUNCTION: STARFLEETOP 0x0043c79f
void tScienceOfficerSystem::fn_0043c79f(int value)
{
    field_b8 = value;
}

// FUNCTION: STARFLEETOP 0x0043c7ac
float tScienceOfficerSystem::vfunction76(float param_1, float param_2)
{
    if (param_1 < field_3c)
    {
        field_3c = param_1;
        return 0.0f;
    }
    param_1 -= field_3c;
    if (field_b0 && field_3c < 3.0)
    {
        field_3c += param_2 * 4.0;
        if (field_3c > 3.0)
            field_3c = 3.0f;
    }
    return param_1;
}

// HYPOTHESIS: the symbol table gives this address no class. It sits among functions of
// tScienceOfficerSystem and uses a member between two of that class's, so it is placed here.
// FUNCTION: STARFLEETOP 0x0043c89e
void tScienceOfficerSystem::fn_0043c89e()
{
    if (field_b4 > 0.0)
        field_b4 = -1.0f;
    else
        field_b4 = 0.5f;
}
