// Unit:      unsorted/fn_0040C26C.cpp
// Functions: 0x0040c26c to 0x0040c29d, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define fn_0040c28c_object_HOLDS_APP 1
#include "unsorted/fn_0040c28c_object.h"
#include "unsorted/tSfcApp3d.h"

// HYPOTHESIS: the object at 0x00898c28, twelve bytes before the flag at 0x00898c34, which is
// tMyApp's size.
// FUNCTION: STARFLEETOP 0x0040c282
// FUNCTION: STARFLEETOP 0x0040c276
// FUNCTION: STARFLEETOP 0x0040c26c
fn_0040c28c_object g_00898c28;

// FUNCTION: STARFLEETOP 0x0040c28c
fn_0040c28c_object *fn_0040c28c()
{
	return g_00898c34 ? 0 : &g_00898c28;
}

// FUNCTION: STARFLEETOP 0x0040c29d
tMyApp::tMyApp()
	: m_8(false)
{
	// HYPOTHESIS: the object at +0x4 is the 3D application; its slots are declared as fn_0040c5e6_Owned.
	m_4 = (fn_0040c5e6_Owned *)new tSfcApp3d;
}
