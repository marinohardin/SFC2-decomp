// Unit:      unsorted/fn_00445A14.cpp
// Functions: 0x00445a14 to 0x00445fe1, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemMask.h"
#include "unsorted/tShip.h"
#include "unsorted/tStoresState.h"

void __cdecl fn_007364c0(char *aDest, const char *aSource);

// FUNCTION: STARFLEETOP 0x00445a14
tShipSystemMask &tShipSystemMask::operator=(const tShipSystemMask &other)
{
	// HYPOTHESIS: the three getters are declared non-const, so the source's constness is cast away.
	tShipSystemMask &source = (tShipSystemMask &) other;
	tDamageState *damage = (tDamageState *) source.fn_00447cf2();
	tStoresState *stores = (tStoresState *) source.fn_00447ce4();
	tOfficerList *officers = (tOfficerList *) source.fn_00447ceb();
	((tDamageState *) field_0xe4)->fn_00450e41(*damage);
	((tStoresState *) field_0xe8)->fn_004457b7(*stores);
	*(tOfficerList *) field_0xec = *officers;
	field_0x4 = other.field_0x4;
	fn_007364c0(field_0x5, other.field_0x5);
	field_0x88 = other.field_0x88;
	return *this;
}
