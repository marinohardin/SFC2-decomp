// Unit:      unsorted/fn_0074C740.cpp
// Functions: 0x0074c740 to 0x0074cd11, 9 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <locale.h>
#include <locale>

// FUNCTION: STARFLEETOP 0x0074cc58
std::_Locinfo::_Locinfo( const char* name )
{
	_Oname = setlocale( LC_ALL, 0 );
	const char* current;
	_Nname = !name || !( current = setlocale( LC_ALL, name ) ) ? "*" : current;
}
