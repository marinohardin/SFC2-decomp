// Unit:      unsorted/tNebula_Global.cpp
// Functions: 0x005088f7 to 0x00508a2f, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNebula_Global.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tNebula_GlobalExt.h"

extern tNebula_GlobalExt g_00967af8;


// MATCH-ONLY: the original stores the address when the program starts; VC6 does that for a value
// returned by an inline function, and writes a plain address into the data. The macro is there
// because the manifest tool reads a definition only when its line holds no parenthesis.
inline fn_00967af4_type* fn_emit_00508919()
{
	return (fn_00967af4_type*)&g_00967af8;
}
#define g_00967af4_VALUE fn_emit_00508919()

// HYPOTHESIS: the pointer to the nebula backdrop; the class other units call it through is a
// placeholder.
// FUNCTION: STARFLEETOP 0x00508919
fn_00967af4_type* g_00967af4 = g_00967af4_VALUE;

// HYPOTHESIS: the original defined the destructor inline and inlined it into the deleting
// destructor (0x005088f7); this unit does not emit the class's vtable, so here it is called.

// FUNCTION: STARFLEETOP 0x005088f7
// FUNCTION: STARFLEETOP 0x00508a2f
tNebula_Global::~tNebula_Global()
{
}
