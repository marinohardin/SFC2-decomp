// Unit:      unsorted/fn_00756E17.cpp
// Functions: 0x00756e17 to 0x00756fce, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>
#include <wchar.h>
#include <xlocinfo.h>

// FUNCTION: STARFLEETOP 0x00756f8d
wint_t __cdecl btowc( int c )
{
	if ( c == EOF )
		return WEOF;
	char byte = (char)c;
	mbstate_t state = 0;
	wchar_t result;
	return _Mbrtowc( &result, &byte, 1, &state, 0 ) < 0 ? WEOF : result;
}
