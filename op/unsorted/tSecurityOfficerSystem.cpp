// Unit:      unsorted/tSecurityOfficerSystem.cpp
// Functions: 0x0043c96c to 0x0043ca94, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSecurityOfficerSystem.h"











// The class adds nothing the destructor has to destroy (as tScienceOfficerSystem's).
// FUNCTION: STARFLEETOP 0x0043c9a4
// FUNCTION: STARFLEETOP 0x0043c9c0
tSecurityOfficerSystem::~tSecurityOfficerSystem()
{
}

// MATCH-ONLY: the compiler emits the vftable, and with it the deleting destructor
// (0x0043c9a4), only in a unit that constructs the class. Its constructor (0x0043c96c) is not
// written yet, so the implicit copy constructor serves as that use.
tSecurityOfficerSystem* fn_copy_security_officer_system(const tSecurityOfficerSystem& other)
{
    return new tSecurityOfficerSystem(other);
}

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

// FUNCTION: STARFLEETOP 0x0043ca2b
bool tSecurityOfficerSystem::fn_0043ca2b(int value)
{
    bool found = false;
    for (int i = 0; i < field_d0; ++i)
    {
        if (field_b0[i] == value)
        {
            found = true;
            for (; i < field_d0 - 1; ++i)
                field_b0[i] = field_b0[i + 1];
            field_b0[--field_d0] = 0;
            i = field_d0;
        }
    }
    return found;
}
