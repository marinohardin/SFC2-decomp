// Unit:      Common/Stats/Stats.cpp
// Functions: 0x00712710 to 0x00712e70, 16 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#include <string>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x007128c0 is not defined in a unit yet.
void fn_007128c0();

// FUNCTION: STARFLEETOP 0x007128b0
void fn_007128b0()
{
	atexit(fn_007128c0);
}

// HYPOTHESIS: three global strings; their names are not known.
// FUNCTION: STARFLEETOP 0x00712a10
// FUNCTION: STARFLEETOP 0x00712930
std::string g_00c7fd40 = ".info";

// FUNCTION: STARFLEETOP 0x00712b70
// FUNCTION: STARFLEETOP 0x00712a90
std::string g_00c7fd30 = ".32";

// HYPOTHESIS: its atexit destructor (0x00712ce0) tests a guard bit at 0x00c7fd50 first; the source of that guard is not known.
// FUNCTION: STARFLEETOP 0x00712ce0
// FUNCTION: STARFLEETOP 0x00712cd0
// FUNCTION: STARFLEETOP 0x00712bf0
std::string g_00c7fd20 = ".64";

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00712d80 is not defined in a unit yet.
void fn_00712d80();

// FUNCTION: STARFLEETOP 0x00712d70
void fn_00712d70()
{
	atexit(fn_00712d80);
}
