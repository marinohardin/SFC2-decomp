// Unit:      Common/Extractor.cpp
// Functions: 0x0070e6f0 to 0x0070edf0, 4 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070edf0
void fn_0070edf0()
{
	atexit( fn_004bd431 );
}
