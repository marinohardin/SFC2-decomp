// Unit:      unsorted/tGenericRectAsset.cpp
// Functions: 0x0067c030 to 0x0067c110, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tAsset.h"
#include "Tiger/tStream.h"

// FUNCTION: STARFLEETOP 0x0067c030
tStream& tGenericRectAsset::vfunction5( tStream& s )
{
	tAsset::vfunction5( s );
	s << (unsigned short)field_5C << (unsigned short)field_5E;
	s << field_60;
	return s;
}

// FUNCTION: STARFLEETOP 0x0067c0a0
tStream& tGenericRectAsset::vfunction6( tStream& s )
{
	tAsset::vfunction6( s );
	unsigned short* p = (unsigned short*)&field_5C;
	s.fn_slot2( p, 2 );
	if ( s.fSwap )
		*p = (unsigned short)( ( *p >> 8 ) | ( *p << 8 ) );
	unsigned short* q = (unsigned short*)&field_5E;
	s.fn_slot2( q, 2 );
	if ( s.fSwap )
		*q = (unsigned short)( ( *q >> 8 ) | ( *q << 8 ) );
	s >> field_60;
	return s;
}
