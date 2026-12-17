// Unit:      unsorted/fn_004B6642.cpp
// Functions: 0x004b6642 to 0x004b6f40, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004b669e is not defined in a unit yet.
void fn_004b669e();

// FUNCTION: STARFLEETOP 0x004b6692
void fn_004b6692()
{
	atexit(fn_004b669e);
}
