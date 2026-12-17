//	tOfficerSystem.cpp: tOfficerSystem's members.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tOfficerSystem.h"

// FUNCTION: STARFLEETOP 0x0043a499
long tOfficerSystem::vfunction101()
{
    return field_80;
}

// FUNCTION: STARFLEETOP 0x0043a4a7
void tOfficerSystem::vfunction105(const tString& param_1)
{
    field_88 = param_1;
}

// FUNCTION: STARFLEETOP 0x0043a4b9
tString* tOfficerSystem::vfunction106()
{
    return &field_88;
}
