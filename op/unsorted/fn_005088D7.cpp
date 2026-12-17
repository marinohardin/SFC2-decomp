// Unit:      unsorted/fn_005088D7.cpp
// Functions: 0x005088d7 to 0x005088e1, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x005088ed is not defined in a unit yet.
void fn_005088ed();

// FUNCTION: STARFLEETOP 0x005088e1
void fn_005088e1()
{
	atexit(fn_005088ed);
}
