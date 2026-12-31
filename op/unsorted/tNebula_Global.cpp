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

// HYPOTHESIS: the preset colours of the backdrop, red, green and blue in 255ths; the name is not
// known. There are five: the pointer above follows directly. The macro is there for the manifest
// tool, as above.
#define g_00967ab8_VALUE { \
	tPoint3( 99.0f / 255.0f, 90.0f / 255.0f, 198.0f / 255.0f ), \
	tPoint3( 192.0f / 255.0f, 61.0f / 255.0f, 186.0f / 255.0f ), \
	tPoint3( 61.0f / 255.0f, 176.0f / 255.0f, 192.0f / 255.0f ), \
	tPoint3( 1.0f, 132.0f / 255.0f, 49.0f / 255.0f ), \
	tPoint3( 180.0f / 255.0f, 0.0f, 0.0f ) }
// FUNCTION: STARFLEETOP 0x00508929
tPoint3 g_00967ab8[5] = g_00967ab8_VALUE;

// HYPOTHESIS: the original defined the destructor inline and inlined it into the deleting
// destructor (0x005088f7); this unit does not emit the class's vtable, so here it is called.

// FUNCTION: STARFLEETOP 0x005088f7
// FUNCTION: STARFLEETOP 0x00508a2f
tNebula_Global::~tNebula_Global()
{
}
