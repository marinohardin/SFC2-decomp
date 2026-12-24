//	tOfficerSystem.cpp: tOfficerSystem's members.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tOfficerSystem.h"

void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);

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

// FUNCTION: STARFLEETOP 0x0043a536
unsigned tOfficerSystem::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
    tRepairableShipSystem::mStreamOutSystemSpecificData(s, aFlags, mode);
    if ((aFlags & 0x08) > 0)
    {
        aFlags = vfunction24((int)&s, aFlags, mode);
        fn_0040ec85(4, &field_80, s, mode, "fOfficerRank");
    }
    else if ((aFlags & 0x20) > 0)
    {
    }
    else if ((aFlags & 0x80) > 0)
    {
        aFlags = vfunction24((int)&s, aFlags, mode);
        fn_0040ec85(4, &field_80, s, mode, "fOfficerRank");
    }
    return aFlags;
}
