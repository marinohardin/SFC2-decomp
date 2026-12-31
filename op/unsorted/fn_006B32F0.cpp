// Unit:      unsorted/fn_006B32F0.cpp
// Functions: 0x006b32f0 to 0x006b37b0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tDDSurface.h"
#include "unsorted/tGDISurface.h"
#include "unsorted/tSysMemSurf.h"
#include "unsorted/tD3DViewSurfMgr.h"
#include "Tiger/tSndMemMgr.h"
#include "dmp3d/glsurface/tDDSurfMgr.h"

// HYPOTHESIS: the slot name follows the field read, the lock count.
// FUNCTION: STARFLEETOP 0x006b32f0
int tDDSurface::mGetLockCnt()
{
    return field_60;
}

// FUNCTION: STARFLEETOP 0x006b3300
unsigned char tGDISurface::mLock()
{
    ++field_0054;
    return 1;
}

// FUNCTION: STARFLEETOP 0x006b3320
long tSysMemSurf::mGetPitch()
{
    if (field_54 > 0)
        return field_5c;
    return 0;
}

// FUNCTION: STARFLEETOP 0x006b3330
void* tSysMemSurf::mGetBitsPtr()
{
    if (field_54 > 0)
        return field_58;
    return 0;
}

// FUNCTION: STARFLEETOP 0x006b3340
unsigned char tD3DViewSurfMgr::mInitFullScreenFlipping(unsigned int, unsigned int, unsigned int, void *, void *, unsigned int)
{
    field_0004 = 6;
    return 0;
}

// FUNCTION: STARFLEETOP 0x006b3350
long tListMemberWithHandle::vfunc_1c()
{
    return field_0c;
}

// Also the slot of mIsCopyComplete: both hold this address.
// FUNCTION: STARFLEETOP 0x006b3bb0
unsigned char tDDSurfMgr::mIsSwapComplete()
{
    field_0004 = 0;
    return 1;
}
