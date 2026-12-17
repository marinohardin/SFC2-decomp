// Unit:      unsorted/fn_00538C59.cpp
// Functions: 0x00538c59 to 0x00538cc5, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00538c6f is not defined in a unit yet.
void fn_00538c6f();

// FUNCTION: STARFLEETOP 0x00538c63
void fn_00538c63()
{
	atexit(fn_00538c6f);
}
