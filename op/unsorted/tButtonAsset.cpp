// Unit:      unsorted/tButtonAsset.cpp
// Functions: 0x006793d0 to 0x00679740, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tButtonAsset_dtor.h"
#include "unsorted/fn_006795f0_write.h"

// FUNCTION: STARFLEETOP 0x006793d0
tButtonAsset::tButtonAsset()
{
	field_114 = 0;
}

// FUNCTION: STARFLEETOP 0x006795f0
tStream& tButtonAsset::vfunction5( tStream& s )
{
	tControlAsset::vfunction5( s );
	fn_006795f0_write( fn_006795f0_write( fn_006795f0_write( s, field_5C ), field_B0 ) << field_EC, field_114 );
	return s;
}

// FUNCTION: STARFLEETOP 0x006796a0
tStream& tButtonAsset::vfunction6( tStream& s )
{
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
	return s;
}

// MATCH-ONLY: never called; it makes VC6 emit 0x006794d0 and its deleting destructor, claimed on
// the inline definition in the header.
void fn_006794d0_emit( tButtonAsset* p )
{
	p->tButtonAsset::~tButtonAsset();
}
