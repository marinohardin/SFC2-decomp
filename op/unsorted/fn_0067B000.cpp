// Unit:      unsorted/fn_0067B000.cpp
// Functions: 0x0067b0b0 to 0x0067b0b0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0067b0b0_owner.h"











// FUNCTION: STARFLEETOP 0x0067b0b0
fn_0067b0b0_owner &fn_0067b0b0_owner::fn_0067b0b0( unsigned long &v )
{
	fn_slot2( &v, 4 );
	if ( fSwap )
	{
		unsigned short hi = ( (unsigned short*)&v )[1];
		unsigned short lo = ( (unsigned short*)&v )[0];
		( (unsigned short*)&v )[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		( (unsigned short*)&v )[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	return *this;
}
