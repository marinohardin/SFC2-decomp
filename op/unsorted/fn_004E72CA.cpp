// Unit:      unsorted/fn_004E72CA.cpp
// Functions: 0x004e72ca to 0x004e72e7, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004e72f3 is not defined in a unit yet.
void fn_004e72f3();

// FUNCTION: STARFLEETOP 0x004e72e7
void fn_004e72e7()
{
	atexit(fn_004e72f3);
}
