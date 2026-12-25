// Unit:      unsorted/tStaticTextAsset.cpp

#include "unsorted/tAsset.h"
#include "Tiger/tStream.h"
#include "unsorted/fn_0068a440_Object.h"

// MATCH-ONLY: the original expands the base destructor into this class's; not claimed.
inline tBoundAsset::~tBoundAsset()
{
}

// FUNCTION: STARFLEETOP 0x0067bc30
tStream& tStaticTextAsset::vfunction5( tStream& s )
{
	tAsset::vfunction5( s );
	s << (unsigned short)field_5C << (unsigned short)field_5E;
	// MATCH-ONLY: the four members from +0x60 are one object of 0x0068a440's class.
	( (fn_0068a440_Object*)&field_60 )->fn_0068a4e0( s );
	return s;
}

// FUNCTION: STARFLEETOP 0x0067bca0
tStream& tStaticTextAsset::vfunction6( tStream& s )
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
	( (fn_0068a440_Object*)&field_60 )->fn_0068a600( s );
	return s;
}

// FUNCTION: STARFLEETOP 0x0067bd00
// FUNCTION: STARFLEETOP 0x0067bd20
tStaticTextAsset::~tStaticTextAsset()
{
}
