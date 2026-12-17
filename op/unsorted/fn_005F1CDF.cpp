// Unit:      unsorted/fn_005F1CDF.cpp
// Functions: 0x005f1cdf to 0x005f1d27, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x005f1d0c is not defined in a unit yet.
void fn_005f1d0c();

// FUNCTION: STARFLEETOP 0x005f1d00
void fn_005f1d00()
{
	atexit(fn_005f1d0c);
}
