// Unit:      unsorted/fn_00672000.cpp
// Functions: 0x00672130 to 0x006729c0, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00672950 is not defined in a unit yet.
void fn_00672950();

// FUNCTION: STARFLEETOP 0x00672940
void fn_00672940()
{
	atexit(fn_00672950);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00672990 is not defined in a unit yet.
void fn_00672990();

// FUNCTION: STARFLEETOP 0x00672980
void fn_00672980()
{
	atexit(fn_00672990);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006729d0 is not defined in a unit yet.
void fn_006729d0();

// FUNCTION: STARFLEETOP 0x006729c0
void fn_006729c0()
{
	atexit(fn_006729d0);
}
