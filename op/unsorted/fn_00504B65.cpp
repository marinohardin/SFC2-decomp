#include "unsorted/tObject_0040ce21.h"

// A factory for tFx_ProximityDetonation, which is in unsorted/tFx_ProximityDetonation.h; empty
// lines keep the line numbers.
#include "unsorted/tFx_ProximityDetonation.h"





// FUNCTION: STARFLEETOP 0x00504b65
tFx_ProximityDetonation* fn_00504b65()
{
	static tObject_0040ce21 marker("That was close!");
	return new tFx_ProximityDetonation;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00504bc1 _$E2
