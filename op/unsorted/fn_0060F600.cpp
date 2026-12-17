// Unit:      unsorted/fn_0060F600.cpp
// Functions: 0x0060f600 to 0x0060ff40, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   sdk-release (harness/units.json)

class c_tNetControl_8D00;

extern c_tNetControl_8D00 *g_00c3b628;

// HYPOTHESIS: the parameter is unused; its type follows the caller in tNetControl.cpp.
// FUNCTION: STARFLEETOP 0x0060f880
c_tNetControl_8D00 *fn_0060f880( int n )
{
	return g_00c3b628;
}

// HYPOTHESIS: a global at 0x00c3b478 of an unnamed class; its constructor 0x0060f950 and destructor 0x00610000 are out of line.
class fn_0060f950_Object
{
public:
	fn_0060f950_Object();
	~fn_0060f950_Object();
};
// FUNCTION: STARFLEETOP 0x0060f8e0
// FUNCTION: STARFLEETOP 0x0060f8d0
fn_0060f950_Object g_00c3b478;

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: a global at 0x00c3b468 built from the empty string.
// The function that registers the destructor with _atexit follows, outside this claim.
// FUNCTION: STARFLEETOP 0x0060f910
fn_0060f640_str g_00c3b468 = "";
