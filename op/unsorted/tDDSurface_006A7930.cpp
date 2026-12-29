// Unit:      unsorted/tDDSurface_006A7930.cpp
// Functions: 0x006a7930 to 0x006a7940, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tDDSurface.h"

// FUNCTION: STARFLEETOP 0x006a7930
long tDDSurface::mGetPitch()
{
    if (field_60 > 0)
        return field_68;
    return 0;
}

// FUNCTION: STARFLEETOP 0x006a7940
void* tDDSurface::mGetBitsPtr()
{
    if (field_60 > 0)
        return field_64;
    return 0;
}
