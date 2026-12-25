// Unit:      unsorted/tGroupCell.cpp
// Functions: 0x0067b0f0 to 0x0067b1e0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tGroupCell.h"
#include "unsorted/fn_006795f0_write.h"

// FUNCTION: STARFLEETOP 0x0067b0f0
tStream& tGroupCell::vfunction1( tStream& stream )
{
	fn_006795f0_write( fn_006795f0_write( fn_006795f0_write( fn_006795f0_write( stream, field_04 ), field_08 ), field_0c ), field_10 );
	return stream;
}

// FUNCTION: STARFLEETOP 0x0067b1e0
tStream& tGroupCell::vfunction2( tStream& stream )
{
	unsigned short* p = (unsigned short*)&field_04;
	stream.fn_slot2( p, 4 );
	if ( stream.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	unsigned short* q = (unsigned short*)&field_08;
	stream.fn_slot2( q, 4 );
	if ( stream.fSwap )
	{
		unsigned short hi = q[1];
		unsigned short lo = q[0];
		q[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		q[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	unsigned short* r = (unsigned short*)&field_0c;
	stream.fn_slot2( r, 4 );
	if ( stream.fSwap )
	{
		unsigned short hi = r[1];
		unsigned short lo = r[0];
		r[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		r[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	unsigned short* t = (unsigned short*)&field_10;
	stream.fn_slot2( t, 4 );
	if ( stream.fSwap )
	{
		unsigned short hi = t[1];
		unsigned short lo = t[0];
		t[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		t[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	return stream;
}
