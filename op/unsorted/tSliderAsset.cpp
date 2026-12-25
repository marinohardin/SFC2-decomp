// Unit:      unsorted/tSliderAsset.cpp
// Functions: 0x0067a760 to 0x0067a8e0, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006795f0_write.h"
#include "unsorted/tSliderAsset.h"
#include "unsorted/c_00678500_members.h"

// FUNCTION: STARFLEETOP 0x0067a760
tStream& tSliderAsset::vfunction5( tStream& s )
{
	tControlAsset::vfunction5( s );
	fn_006795f0_write( fn_006795f0_write( s, field_B0, field_B2 ), field_B4 ) << field_B8;
	return s;
}

// FUNCTION: STARFLEETOP 0x0067a820
tStream& tSliderAsset::vfunction6( tStream& s )
{
	tControlAsset::vfunction6( s );
	unsigned short* w = (unsigned short*)&field_B0;
	s.fn_slot2( w, 2 );
	if ( s.fSwap )
		*w = (unsigned short)( ( *w >> 8 ) | ( *w << 8 ) );
	unsigned short* h = w + 1;	// field_B2
	s.fn_slot2( h, 2 );
	if ( s.fSwap )
		*h = (unsigned short)( ( *h >> 8 ) | ( *h << 8 ) );
	unsigned short* p = (unsigned short*)&field_B4;
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	s >> field_B8;
	return s;
}

// FUNCTION: STARFLEETOP 0x0067a8c0
// FUNCTION: STARFLEETOP 0x0067a8e0
tSliderAsset::~tSliderAsset()
{
}
