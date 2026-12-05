// Unit:      unsorted/fn_005F722E.cpp
// Functions: 0x005f722e to 0x005f72ab, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a global of a byte-sized flag and a dword, both zeroed by its inline constructor.
class fn_005f722e_Object
{
public:
	fn_005f722e_Object() : field_0(false), field_4(0) {}

	bool field_0;
	long field_4;
};

// FUNCTION: STARFLEETOP 0x005f722e
fn_005f722e_Object g_00c399c0;

// HYPOTHESIS: a global optex at 0x00c399a8; the original's name is not known.
// FUNCTION: STARFLEETOP 0x005f726e
tOptex g_00c399a8;
