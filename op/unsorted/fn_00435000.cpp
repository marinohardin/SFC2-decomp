// Unit:      unsorted/fn_00435000.cpp
// Functions: 0x0043506a to 0x0043509f, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define PART_GLOBAL_OBJECT
#include "Tiger/tpart.h"
#include "Tiger/tFSSession.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00435076 is not defined in a unit yet.
void fn_00435076();

// FUNCTION: STARFLEETOP 0x0043506a
void fn_0043506a()
{
	atexit(fn_00435076);
}

#define TWMEMORYPART_DESTRUCTOR
#include "Tiger/twMemoryPart.h"
#include "unsorted/tApplication.h"
extern twMemoryPart g_00905a30;

// HYPOTHESIS: the atexit destructor of the global, written out as the object is defined elsewhere.
// FUNCTION: STARFLEETOP 0x00435076
void fn_00435076()
{
	g_00905a30.twMemoryPart::~twMemoryPart();
}

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_00905a2c_Answer
{
public:
	g_00905a2c_Answer() { value = ((tApplication *)&g_00905a30)->fn_00637810(); }
	bool value;
};

// HYPOTHESIS: what the part answers at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00435085
g_00905a2c_Answer g_00905a2c;

// HYPOTHESIS: the global twFileSystemPart at 0x00905a20; its name is not known.
// FUNCTION: STARFLEETOP 0x0043509f
twFileSystemPart g_00905a20;
