// Unit:      unsorted/fn_004FDB8E.cpp
// Functions: 0x004fdb8e to 0x004fdb8e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_MaulerMuzzleFlash.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: as fn_004fe786, for the muzzle flash.
// FUNCTION: STARFLEETOP 0x004fdb8e
tFx_MaulerMuzzleFlash *fn_004fdb8e( float aValue )
{
	static tObject_0040ce21 report( "Don't look into the light!" );
	return new tFx_MaulerMuzzleFlash( aValue );
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004fdbf1 _$E2
