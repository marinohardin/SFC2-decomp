// Unit:      unsorted/fn_00434F19.cpp
// Functions: 0x00434f19 to 0x00434f97, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define PART_GLOBAL_OBJECT
#include "Tiger/tsay.h"
#include "Tiger/twdebug.h"
#define TWMEMORYPART_DESTRUCTOR
#define TPAGING_INLINE_CONSTRUCTOR	// MATCH-ONLY: see Tiger/tpaging.h
#include "Tiger/twMemoryPart.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00434f25 is not defined in a unit yet.
void fn_00434f25();

// FUNCTION: STARFLEETOP 0x00434f19
void fn_00434f19()
{
	atexit(fn_00434f25);
}

#include "Tiger/twClock.h"
#include "unsorted/tApplication.h"
extern twClock g_00905ad8;

// HYPOTHESIS: the atexit destructor of the global, written out as the object is defined elsewhere.
// FUNCTION: STARFLEETOP 0x00434f25
void fn_00434f25()
{
	g_00905ad8.twClock::~twClock();
}

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_00905ad0_Answer
{
public:
	g_00905ad0_Answer() { value = ((tApplication *)&g_00905ad8)->fn_00637810(); }
	bool value;
};

// HYPOTHESIS: what the part answers at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00434f34
g_00905ad0_Answer g_00905ad0;

// HYPOTHESIS: the global twDebugPart at 0x00905a70; its name is not known.
// FUNCTION: STARFLEETOP 0x00434f4e
twDebugPart g_00905a70;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00434f64 is not defined in a unit yet.
void fn_00434f64();

// FUNCTION: STARFLEETOP 0x00434f58
void fn_00434f58()
{
	atexit(fn_00434f64);
}

// HYPOTHESIS: the atexit destructor of the global, written out as the object is defined elsewhere.
// FUNCTION: STARFLEETOP 0x00434f64
void fn_00434f64()
{
	g_00905a70.twDebugPart::~twDebugPart();
}

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_00905a68_Answer
{
public:
	g_00905a68_Answer() { value = ((tApplication *)&g_00905a70)->fn_00637810(); }
	bool value;
};

// HYPOTHESIS: what the part answers at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00434f73
g_00905a68_Answer g_00905a68;

// HYPOTHESIS: the global twMemoryPart at 0x00905a30; its name is not known.
// FUNCTION: STARFLEETOP 0x00434f8d
twMemoryPart g_00905a30;

// The part's compiler-made constructor, emitted for the global above.
// FUNCTION: STARFLEETOP 0x00434f97 ??0twMemoryPart@@QAE@XZ
