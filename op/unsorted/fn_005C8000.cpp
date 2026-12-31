// Unit:      unsorted/fn_005C8000.cpp
// Functions: 0x005c800e to 0x005c8026, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c800e
void fn_005c800e()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c801a
void fn_005c801a()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c8026
void fn_005c8026()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005c8047
void fn_005c8047()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005c8068
void fn_005c8068()
{
	atexit(fn_004bd431);
}
