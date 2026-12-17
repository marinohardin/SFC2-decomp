// Unit:      unsorted/fn_005F6615.cpp
// Functions: 0x005f6615 to 0x005f6cbb, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: ecx points at a pointer or integer base; its class is unknown, so it is a free __fastcall.
// FUNCTION: STARFLEETOP 0x005f6a75
int __fastcall fn_005f6a75(int* base)
{
	return *base + 0x10;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f6ca3
void fn_005f6ca3()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f6caf
void fn_005f6caf()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f6cbb
void fn_005f6cbb()
{
	atexit(fn_004bd431);
}
