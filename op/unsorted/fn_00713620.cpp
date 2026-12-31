// Unit:      unsorted/fn_00713620.cpp
// Functions: 0x00713620 to 0x007136a0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/DynamicAllocator.h"
#include "unsorted/tSwitchThreadState.h"

// MATCH-ONLY: the cast; 0x006f5730 is a body the linker shares, claimed under the name of
// tAllocatedClass's setter.
// FUNCTION: STARFLEETOP 0x00713620
void tSwitchThreadState::SetDefaultThreadObjectUse( eUse defaultThreadObjectUse )
{
	( (tAllocatedClass*)this )->mSetAllocatorID( defaultThreadObjectUse );
	fSetup = true;
}

// FUNCTION: STARFLEETOP 0x00713640
tSwitchThreadState::~tSwitchThreadState()
{
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00713670
void fn_00713670()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c7fd88;
extern int g_00c7fd8c;

class fn_00713690_owner
{
public:
	void fn_00713690();
};

// FUNCTION: STARFLEETOP 0x00713690
void fn_00713690_owner::fn_00713690()
{
	g_00c7fd88 = 0;
	g_00c7fd8c = 0;
}
