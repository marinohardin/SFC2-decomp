// Unit:      unsorted/fn_0043529B.cpp
// Functions: 0x0043529b to 0x004352f7, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define TWSOUNDPART_DESTRUCTOR	// MATCH-ONLY: declared, so no implicit copy of 0x0043530d is made here
#define PART_GLOBAL_OBJECT
#include "Tiger/twCoopThreadPart.h"
#include "Tiger/twSoundPart.h"
#include "Tiger/tvectormath.h"
#include "unsorted/tApplication.h"

extern twCoopThreadPart g_00903d90;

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

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_00903d8c_Answer
{
public:
	g_00903d8c_Answer() { value = ((tApplication *)&g_00903d90)->fn_00637810(); }
	bool value;
};

// HYPOTHESIS: what the part answers at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x004352bc
g_00903d8c_Answer g_00903d8c;

// HYPOTHESIS: a global matrix, built as the identity; its name is not known.
// FUNCTION: STARFLEETOP 0x004352d1
tMatrix g_00903d48;

// HYPOTHESIS: the global twSoundPart at 0x00903ba8; its name is not known.
// FUNCTION: STARFLEETOP 0x00435303
// FUNCTION: STARFLEETOP 0x004352f7
// FUNCTION: STARFLEETOP 0x004352ed
twSoundPart g_00903ba8;
