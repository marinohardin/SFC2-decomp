// Unit:      unsorted/tTextButtonAsset.cpp
// Functions: 0x00679e10 to 0x0067a010, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tButtonAsset_dtor.h"
#include "unsorted/fn_006795f0_write.h"

// FUNCTION: STARFLEETOP 0x00679e10
tStream& tTextButtonAsset::vfunction5( tStream& s )
{
	// MATCH-ONLY: the original expands tButtonAsset::vfunction5 (0x006795f0) here; the profile
	// does not inline it across units, so its body is written out.
	tControlAsset::vfunction5( s );
	fn_006795f0_write( fn_006795f0_write( fn_006795f0_write( s, field_5C ), field_B0 ) << field_EC, field_114 );
	s << (unsigned short)field_148 << (unsigned short)field_14A;
	return field_118.fn_00684c90( s );
}

// FUNCTION: STARFLEETOP 0x00679f20
tStream& tTextButtonAsset::vfunction6( tStream& s )
{
	// MATCH-ONLY: tButtonAsset::vfunction6 (0x006796a0), written out as above.
	tControlAsset::vfunction6( s );
	unsigned short* p = (unsigned short*)&field_5C;
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	field_B0.fn_0068a600( s );
	unsigned short* q = (unsigned short*)&field_114;
	tStream& t = s >> field_EC;
	t.fn_slot2( q, 4 );
	if ( t.fSwap )
	{
		unsigned short hi = q[1];
		unsigned short lo = q[0];
		q[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		q[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	unsigned short* w = (unsigned short*)&field_148;
	s.fn_slot2( w, 2 );
	if ( s.fSwap )
		*w = (unsigned short)( ( *w >> 8 ) | ( *w << 8 ) );
	unsigned short* h = w + 1;	// field_14A
	s.fn_slot2( h, 2 );
	if ( s.fSwap )
		*h = (unsigned short)( ( *h >> 8 ) | ( *h << 8 ) );
	return field_118.fn_00684c30( s );
}
