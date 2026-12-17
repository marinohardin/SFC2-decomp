// Unit:      unsorted/fn_005419E4.cpp
// Functions: 0x005419e4 to 0x00541a72, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00541a57 is not defined in a unit yet.
void fn_00541a57();

// FUNCTION: STARFLEETOP 0x00541a4b
void fn_00541a4b()
{
	atexit(fn_00541a57);
}
