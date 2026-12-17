// Unit:      unsorted/fn_00485000.cpp
// Functions: 0x0048565e to 0x00485df3, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the type of this global is unknown.
extern char g_00915668;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_00915668.
// FUNCTION: STARFLEETOP 0x004857c2
char *fn_004857c2()
{
	return &g_00915668;
}

// HYPOTHESIS: a locked value; no name for the class is recovered. tState_SupplyDock holds two
// members with a tOptex at +0x4.
class fn_0048589c_Lock
{
public:
	fn_0048589c_Lock();

	// HYPOTHESIS: the member's type and meaning are not recovered.
	long m00;
	tOptex m04;
};

// FUNCTION: STARFLEETOP 0x0048589c
fn_0048589c_Lock::fn_0048589c_Lock()
	: m00( 0 ), m04( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}
