// Unit:      unsorted/tRadioGroupAsset.cpp
// Functions: 0x0067b5e0 to 0x0067b8c0, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tVisGroupAsset_dtor.h"
#include "unsorted/fn_0067aef0_vector.h"

// The original expands tVisGroupAsset::vfunction6 (0x0067aef0) here, then reads the name, which
// streams older than version 0x99 do not have.
// FUNCTION: STARFLEETOP 0x0067b5e0
tStream& tRadioGroupAsset::vfunction6( tStream& s )
{
	tAsset::vfunction6( s );
	unsigned short* p = (unsigned short*)&field_BC;
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	s >> (fn_0067aef0_vector&)field_5C;
	field_6C.fn_0067f6e0( s );
	if ( (unsigned short)field_5A >= 0x99 )
		s >> field_C0;
	return s;
}
