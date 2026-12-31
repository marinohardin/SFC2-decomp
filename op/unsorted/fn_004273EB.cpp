// Unit:      unsorted/fn_004273EB.cpp
// Functions: 0x004273eb to 0x00427fb2, 36 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00427c5f
void fn_00427c5f()
{
	atexit( fn_004bd431 );
}
