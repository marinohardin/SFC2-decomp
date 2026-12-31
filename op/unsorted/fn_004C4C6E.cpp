// Unit:      unsorted/fn_004C4C6E.cpp
// Functions: 0x004c4c6e to 0x004c4cc0, 9 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHelpMgr_SFC.h"

extern "C" int atexit(void (*func)(void));

void fn_004bd431();

// HYPOTHESIS: the exit registration of a static with an empty destructor (0x004bd431), at the
// start of the object; written as a function.
// FUNCTION: STARFLEETOP 0x004c4c62
void fn_004c4c62()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the global help manager; its name is not known.
// FUNCTION: STARFLEETOP 0x004c4ccc
// FUNCTION: STARFLEETOP 0x004c4cc0
// FUNCTION: STARFLEETOP 0x004c4cb6
tHelpMgr_SFC g_009252b8;

// MATCH-ONLY: the original stores the address at run time, which VC6 does for a value that
// comes through an inline function; a plain address is stored in the image.
inline tHelpMgr_Base *fn_emit_004c4cdb()
{
	return &g_009252b8;
}
// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_004c4cdb_value fn_emit_004c4cdb()

// HYPOTHESIS: the help manager as the other units see it, through its base.
// FUNCTION: STARFLEETOP 0x004c4cdb
tHelpMgr_Base *g_009252b4 = fn_emit_004c4cdb_value;
