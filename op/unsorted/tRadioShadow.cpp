//	tRadioShadow.cpp: tRadioShadow (RTTI, vtable 0x007a0ed8); original file unknown.
// Unit:      unsorted/tRadioShadow.cpp
// Functions: 0x004a041e to 0x004a0432, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShadowValues.h"

// MATCH-ONLY: never called; it makes VC6 emit slot 2 (0x004a0432), which
// unsorted/tShadowValues.h defines inline.
#pragma inline_depth( 0 )
tRadioShadow *fn_004a0432_emit()
{
	return new tRadioShadow;
}
#pragma inline_depth()
