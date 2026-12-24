// Unit:      unsorted/fn_005E4C77.cpp
// Functions: 0x005e4c77 to 0x005e4dec, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

#include "unsorted/fn_005ea9ce_pred.h"
#include "unsorted/tMetaMapControl.h"

// FUNCTION: STARFLEETOP 0x005e4cc3
fn_005ea9ce_pred::fn_005ea9ce_pred( const fn_005ea9ce_elem& elem ) : m_00( elem )
{
}

// MATCH-ONLY: never called; it makes VC6 emit tMetaMapSprite's implicit copy constructor
// (0x005e4d1c).
void fn_005e4d1c_use( tMetaMapSprite* p, const tMetaMapSprite& sprite )
{
	new ((void*)p) tMetaMapSprite( sprite );
}

// The copy constructor is implicit: it stores the vftable after the members.
// FUNCTION: STARFLEETOP 0x005e4d1c ??0tMetaMapSprite@@QAE@ABV0@@Z
