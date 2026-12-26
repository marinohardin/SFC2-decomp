#include "unsorted/tAsset.h"
#include "Tiger/tStream.h"

// HYPOTHESIS: swaps the two bytes of a short; the other writers expand the same code.
void fn_00689930( short& v );
// HYPOTHESIS: the stream operators of field_6C's vector; their return types are not known.
void fn_00689480( tStream& s, std::vector<c_00689740_Entry>& v );
void fn_00689590( tStream& s, std::vector<c_00689740_Entry>& v );

// HYPOTHESIS: field_5C and field_5E are one member, a pair of shorts with inline stream operators:
// only their second short goes through the out-of-line helpers 0x00689930 and 0x00689f00.

// FUNCTION: STARFLEETOP 0x006896d0
tTableAsset::tTableAsset()
{
	field_5E = 0;
	field_5C = 0;
	field_62 = 0;
	field_60 = 0;
	field_66 = 5;
	field_64 = 5;
	field_68 = 0;
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00689720
tTableAsset *tTableAsset::scalar_deleting_destructor( unsigned char flags )
{
	this->tTableAsset::~tTableAsset();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor: the vector's, then tAsset's own (0x00677ca0).
// FUNCTION: STARFLEETOP 0x00689740 ??1tTableAsset@@UAE@XZ

// FUNCTION: STARFLEETOP 0x006897e0
tStream& tTableAsset::vfunction5( tStream& s )
{
	tAsset::vfunction5( s );
	// MATCH-ONLY: field_5C's writer is spelled out: with operator<< its local takes the
	// parameter's stack slot, which the original gives to field_68's.
	unsigned short a = field_5C;
	if ( s.fSwap )
		a = (unsigned short)( ( a >> 8 ) | ( a << 8 ) );
	tStream& t = s.fn_slot3( &a, 2 );
	short v = field_5E;
	if ( t.fSwap )
		fn_00689930( v );
	t.fn_slot3( &v, 2 );
	s << (unsigned short)field_60 << (unsigned short)field_62 << (unsigned short)field_64
		<< (unsigned short)field_66 << (unsigned long)field_68;
	fn_00689480( s, field_6C );
	return s;
}

// HYPOTHESIS: swaps the two bytes of the value.
// FUNCTION: STARFLEETOP 0x00689930
void fn_00689930( short &value )
{
	value = (short)( ( (unsigned short)value >> 8 ) | ( value << 8 ) );
}

// FUNCTION: STARFLEETOP 0x00689950
tStream& tTableAsset::vfunction6( tStream& s )
{
	tAsset::vfunction6( s );
	unsigned short* p = (unsigned short*)&field_5C;
	s.fn_slot2( p, 2 );
	if ( s.fSwap )
		*p = (unsigned short)( ( *p >> 8 ) | ( *p << 8 ) );
	s.fn_00689f00( ( (short*)p )[1] );
	unsigned short* q = (unsigned short*)&field_60;
	s.fn_slot2( q, 2 );
	if ( s.fSwap )
		*q = (unsigned short)( ( *q >> 8 ) | ( *q << 8 ) );
	unsigned short* r = (unsigned short*)&field_62;
	s.fn_slot2( r, 2 );
	if ( s.fSwap )
		*r = (unsigned short)( ( *r >> 8 ) | ( *r << 8 ) );
	unsigned short* t = (unsigned short*)&field_64;
	s.fn_slot2( t, 2 );
	if ( s.fSwap )
		*t = (unsigned short)( ( *t >> 8 ) | ( *t << 8 ) );
	unsigned short* u = (unsigned short*)&field_66;
	s.fn_slot2( u, 2 );
	if ( s.fSwap )
		*u = (unsigned short)( ( *u >> 8 ) | ( *u << 8 ) );
	unsigned short* w = (unsigned short*)&field_68;
	s.fn_slot2( w, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = w[1];
		unsigned short lo = w[0];
		w[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		w[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	fn_00689590( s, field_6C );
	return s;
}
