// Unit:      unsorted/fn_00484000.cpp
// Functions: 0x00484090 to 0x004840e3, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0048409c is not defined in a unit yet.
void fn_0048409c();

// FUNCTION: STARFLEETOP 0x00484090
void fn_00484090()
{
	atexit(fn_0048409c);
}

// HYPOTHESIS: a global std::string at 0x009155f8; its name is not known.
// FUNCTION: STARFLEETOP 0x004840ef
// FUNCTION: STARFLEETOP 0x004840e3
// FUNCTION: STARFLEETOP 0x004840b0
std::string g_009155f8 = "StarfleetCommand2";
