// Unit:      unsorted/tBrowserAsset.cpp

#include "unsorted/tAsset.h"
#include "unsorted/fn_006795f0_write.h"

// MATCH-ONLY: the original expands the base destructor into this class's; not claimed.
inline tBoundAsset::~tBoundAsset()
{
}

// FUNCTION: STARFLEETOP 0x0067bde0
tStream& tBrowserAsset::vfunction5( tStream& s )
{
	tAsset::vfunction5( s );
	s << (unsigned short)field_5C << (unsigned short)field_5E;
	fn_006795f0_write( s << field_60, field_88 );
	return s;
}

// FUNCTION: STARFLEETOP 0x0067be90
tStream& tBrowserAsset::vfunction6( tStream& s )
{
	tAsset::vfunction6( s );
	unsigned short* w = (unsigned short*)&field_5C;
	s.fn_slot2( w, 2 );
	if ( s.fSwap )
		*w = (unsigned short)( ( *w >> 8 ) | ( *w << 8 ) );
	unsigned short* h = (unsigned short*)&field_5E;
	s.fn_slot2( h, 2 );
	if ( s.fSwap )
		*h = (unsigned short)( ( *h >> 8 ) | ( *h << 8 ) );
	unsigned short* p = (unsigned short*)&field_88;
	tStream& t = s >> field_60;
	t.fn_slot2( p, 4 );
	if ( t.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	return s;
}

// FUNCTION: STARFLEETOP 0x0067bf30
// FUNCTION: STARFLEETOP 0x0067bf50
tBrowserAsset::~tBrowserAsset()
{
}
