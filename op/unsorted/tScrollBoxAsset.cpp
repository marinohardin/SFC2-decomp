// Unit:      unsorted/tScrollBoxAsset.cpp
// Functions: 0x0067a470 to 0x0067a650, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006795f0_write.h"
#include "unsorted/c_00678500_members.h"

// FUNCTION: STARFLEETOP 0x0067a470
tStream& tScrollBoxAsset::vfunction5( tStream& s )
{
	tControlAsset::vfunction5( s );
	fn_006795f0_write( s, field_B0, field_B2 ) << (unsigned long)field_B4 << (unsigned long)field_B8 << field_BC;
	return s;
}

// FUNCTION: STARFLEETOP 0x0067a560
tStream& tScrollBoxAsset::vfunction6( tStream& s )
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
	unsigned short* q = (unsigned short*)&field_B8;
	s.fn_slot2( q, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = q[1];
		unsigned short lo = q[0];
		q[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		q[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	s >> field_BC;
	return s;
}

// FUNCTION: STARFLEETOP 0x0067a630
// FUNCTION: STARFLEETOP 0x0067a650
tScrollBoxAsset::~tScrollBoxAsset()
{
}
