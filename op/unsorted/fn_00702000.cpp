// Unit:      unsorted/fn_00702000.cpp
// Functions: 0x00702a10 to 0x00702d40, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00702d40
void fn_00702d40()
{
	atexit( fn_004bd431 );
}
