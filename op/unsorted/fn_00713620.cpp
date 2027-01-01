// Unit:      unsorted/fn_00713620.cpp
// Functions: 0x00713620 to 0x007136a0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/AutoPtr.h"	// before any header that brings in the compiler's own <memory>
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

#include "unsorted/g_00c7fd88_Owner.h"

// FUNCTION: STARFLEETOP 0x007136b0
// FUNCTION: STARFLEETOP 0x007136a0
// FUNCTION: STARFLEETOP 0x00713690
std::auto_ptr<nSwitch::tSwitch> g_00c7fd88_Owner::fSwitch;
