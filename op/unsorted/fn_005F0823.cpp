// Unit:      unsorted/fn_005F0823.cpp
// Functions: 0x005f0823 to 0x005f0856, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f080d
void fn_005f080d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global std::string at 0x00c395f0; its name is not known.
// FUNCTION: STARFLEETOP 0x005f0862
// FUNCTION: STARFLEETOP 0x005f0856
// FUNCTION: STARFLEETOP 0x005f0823
std::string g_00c395f0 = "MissionRelayNameC";
