// Unit:      unsorted/tEntity_Astral_Hypermass_004113D5.cpp
// Functions: 0x004113d5 to 0x004113d5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity_Astral_Hypermass.h"
#include "unsorted/tFx_Hypermass.h"

tFx_Hypermass *fn_004f851f();

// HYPOTHESIS: the constructor of tEntity_Astral_Hypermass: it stores that class's vftable over
// tEntity_Astral's. The symbol table gives it no class.
// FUNCTION: STARFLEETOP 0x004113d5
tEntity_Astral_Hypermass::tEntity_Astral_Hypermass()
	: field_0x1bc((int)fn_004f851f())
{
	fProperties |= 3;
	fClassification |= 0x8000;
	fRadius = 50.0f;
}
