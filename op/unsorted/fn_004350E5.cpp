// Unit:      unsorted/fn_004350E5.cpp
// Functions: 0x004350e5 to 0x00435132, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004350f1 is not defined in a unit yet.
void fn_004350f1();

// FUNCTION: STARFLEETOP 0x004350e5
void fn_004350e5()
{
	atexit(fn_004350f1);
}

#define PART_GLOBAL_OBJECT
#include "Tiger/tpart.h"
#include "Tiger/tFSSession.h"
extern twFileSystemPart g_00905a20;

// HYPOTHESIS: the atexit destructor of the global, written out as the object is defined elsewhere.
// FUNCTION: STARFLEETOP 0x004350f1
void fn_004350f1()
{
	g_00905a20.twFileSystemPart::~twFileSystemPart();
}

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_00905a18_Flag
{
public:
	g_00905a18_Flag() { value = true; }
	bool value;
};

// HYPOTHESIS: a flag set at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00435100
g_00905a18_Flag g_00905a18;

#define TCOOPTHREADPART_DESTRUCTOR	// MATCH-ONLY: declared, so no implicit copy of 0x00435137 is made here
#include "Tiger/twCoopThreadPart.h"

// HYPOTHESIS: the game's cooperative thread part, a global at 0x00903d90; its name is not known.
// Its constructor (0x004351e6) is the compiler's, which the header does not declare.
// FUNCTION: STARFLEETOP 0x00435128
// FUNCTION: STARFLEETOP 0x0043511c
// FUNCTION: STARFLEETOP 0x00435112
twCoopThreadPart g_00903d90;
