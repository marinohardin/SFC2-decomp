// Unit:      unsorted/tGenericBmpAsset.cpp

#include "unsorted/tAsset.h"
#include "Tiger/tStream.h"

void fn_00676a00( unsigned short* p );

// FUNCTION: STARFLEETOP 0x0067c1a0
tStream& tGenericBmpAsset::vfunction5( tStream& s )
{
	tAsset::vfunction5( s );
	// MATCH-ONLY: the original expands the base's writers here and calls the swap of the second
	// value, which tStream.h's operator<<( unsigned long ) has written out.
	tStream& t = s << (unsigned long)field_5C;
	{
		unsigned long out = field_62;
		if ( t.fSwap )
			fn_00676a00( (unsigned short*)&out );
		t.fn_slot3( &out, 4 );
	}
	// MATCH-ONLY: the second byte goes to the stream the first write returns, as in tBmpAsset.
	tStream* u;
	{
		char c = field_6A;
		u = &s.fn_slot3( &c, 1 );
	}
	{
		char c = field_6B;
		u->fn_slot3( &c, 1 );
	}
	s << field_70;
	return s;
}

// FUNCTION: STARFLEETOP 0x0067c260
tStream& tGenericBmpAsset::vfunction6( tStream& s )
{
	tAsset::vfunction6( s );
	unsigned short* p = (unsigned short*)&field_5C;
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	unsigned short* q = (unsigned short*)&field_62;
	s.fn_slot2( q, 4 );
	if ( s.fSwap )
		fn_00676a00( q );
	s.fn_slot2( &field_6A, 1 ).fn_slot2( &field_6B, 1 );
	s >> field_70;
	return s;
}

// MATCH-ONLY: the destructor is implicit: it destroys the members and the base. Only its scalar
// deleting destructor is claimed.
// FUNCTION: STARFLEETOP 0x0067c2f0
tGenericBmpAsset::~tGenericBmpAsset()
{
}
