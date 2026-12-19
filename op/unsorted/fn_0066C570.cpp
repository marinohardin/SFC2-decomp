// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_0066C570.cpp
// Functions: 0x0066c570 to 0x0066c570, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tstring.h"
#include "Tiger/tUniFont.h"

eTypeface _GetTypefacebyName( const tString &name );

// HYPOTHESIS: the owner is unknown; the function hands its argument on and does not use this.
class fn_0066c570_owner
{
public:
	eTypeface fn_0066c570( const tString &name );
};

// FUNCTION: STARFLEETOP 0x0066c570
eTypeface fn_0066c570_owner::fn_0066c570( const tString &name )
{
	return _GetTypefacebyName( name );
}
