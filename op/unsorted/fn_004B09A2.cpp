// Unit:      unsorted/fn_004B09A2.cpp
// Functions: 0x004b09a2 to 0x004b09f9, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004b09b8 is not defined in a unit yet.
void fn_004b09b8();

// FUNCTION: STARFLEETOP 0x004b09ac
void fn_004b09ac()
{
	atexit(fn_004b09b8);
}
