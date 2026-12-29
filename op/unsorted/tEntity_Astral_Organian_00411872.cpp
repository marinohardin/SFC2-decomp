// Unit:      unsorted/tEntity_Astral_Organian_00411872.cpp
// Functions: 0x00411872 to 0x00411872, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity_Astral_Organian.h"

tFx_Organian *fn_004ffd9c();

// FUNCTION: STARFLEETOP 0x00411872
tEntity_Astral_Organian::tEntity_Astral_Organian()
	: field_0x1bc(fn_004ffd9c())
{
	fProperties |= 1;
}
