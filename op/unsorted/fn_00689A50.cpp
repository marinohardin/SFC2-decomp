// Unit:      unsorted/fn_00689A50.cpp
// Functions: 0x00689a50 to 0x00689f30, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tStream.h"

// FUNCTION: STARFLEETOP 0x00689f00
tStream& tStream::fn_00689f00( short& v )
{
	fn_slot2( &v, 2 );
	if ( fSwap )
	{
		unsigned short &u = (unsigned short &)v;
		u = (unsigned short)( ( u >> 8 ) | ( u << 8 ) );
	}
	return *this;
}
