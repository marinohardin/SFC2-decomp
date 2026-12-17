// Unit:      unsorted/fn_006EC000.cpp
// Functions: 0x006ec1c0 to 0x006ecf80, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006ece50 is not defined in a unit yet.
void fn_006ece50();

// FUNCTION: STARFLEETOP 0x006ece40
void fn_006ece40()
{
	atexit(fn_006ece50);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006ecea0 is not defined in a unit yet.
void fn_006ecea0();

// FUNCTION: STARFLEETOP 0x006ece90
void fn_006ece90()
{
	atexit(fn_006ecea0);
}
