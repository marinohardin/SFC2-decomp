// Unit:      unsorted/fn_0043529B.cpp
// Functions: 0x0043529b to 0x004352f7, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define PART_GLOBAL_OBJECT
#include "Tiger/twCoopThreadPart.h"
#include "Tiger/twSoundPart.h"

// FUNCTION: STARFLEETOP 0x0043529b
void* twCoopThreadPart::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->fn_00435132();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// HYPOTHESIS: the global twSoundPart at 0x00903ba8; its name is not known.
// FUNCTION: STARFLEETOP 0x004352ed
twSoundPart g_00903ba8;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00435303 is not defined in a unit yet.
void fn_00435303();

// FUNCTION: STARFLEETOP 0x004352f7
void fn_004352f7()
{
	atexit(fn_00435303);
}
