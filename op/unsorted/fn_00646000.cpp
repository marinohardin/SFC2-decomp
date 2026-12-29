// Unit:      unsorted/fn_00646000.cpp
// Functions: 0x006461f0 to 0x00646220, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tgSound.h"

// MATCH-ONLY: never called; the call makes this unit emit the destructor (0x006461f0), which
// Tiger/tgSound.h claims.
void fn_006461f0_emit( tChannelAttributes* p )
{
	p->tChannelAttributes::~tChannelAttributes();
}

// Slot 4, and slots 2 and 3 (one shared body), of the vtable of t3DSoundProfile (0x007b6fe8).

// FUNCTION: STARFLEETOP 0x00646200
void t3DSoundProfile::mSet3DSoundPosition(tPoint3* aPoint)
{
	f3DSoundPosition.x = aPoint->x;
	f3DSoundPosition.y = aPoint->y;
	f3DSoundPosition.z = aPoint->z;
}

// FUNCTION: STARFLEETOP 0x00646220
void t3DSoundProfile::mSet3DSoundPosition(float aX, float aY, float aZ)
{
	f3DSoundPosition.x = aX;
	f3DSoundPosition.y = aY;
	f3DSoundPosition.z = aZ;
}
