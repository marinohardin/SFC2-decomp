// Unit:      unsorted/fn_006FDFE0.cpp
// Functions: 0x006fdfe0 to 0x006fe020, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x006fe020
void fn_006fe020()
{
	atexit( fn_004bd431 );
}
