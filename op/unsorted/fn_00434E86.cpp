// Unit:      unsorted/fn_00434E86.cpp
// Functions: 0x00434e86 to 0x00434eb3, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00434e92 is not defined in a unit yet.
void fn_00434e92();

// FUNCTION: STARFLEETOP 0x00434e86
void fn_00434e86()
{
	atexit(fn_00434e92);
}

#include "Tiger/tFSCookiePart.h"
extern tFSCookiePart g_00905b00;

// HYPOTHESIS: the atexit destructor of the global, written out as the object is defined elsewhere.
// FUNCTION: STARFLEETOP 0x00434e92
void fn_00434e92()
{
	g_00905b00.tFSCookiePart::~tFSCookiePart();
}

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_00905af8_Flag
{
public:
	g_00905af8_Flag() { value = true; }
	bool value;
};

// HYPOTHESIS: a flag set at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00434ea1
g_00905af8_Flag g_00905af8;

#include "Tiger/twClock.h"

// HYPOTHESIS: the clock part at 0x00905ad8; its name is not known.
// FUNCTION: STARFLEETOP 0x00434eb3
twClock g_00905ad8;
