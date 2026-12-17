// Unit:      unsorted/tSecurityOfficerSystem.cpp
// Functions: 0x0043c96c to 0x0043ca94, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSecurityOfficerSystem.h"











// HYPOTHESIS: the symbol table gives this address no class. It sits among functions of
// tSecurityOfficerSystem, so it is placed here.
// FUNCTION: STARFLEETOP 0x0043ca04
bool tSecurityOfficerSystem::fn_0043ca04(int value)
{
    bool result = true;
    int& count = field_d0;
    if (count >= 8)
        result = false;
    else
        field_b0[count++] = value;
    return result;
}
