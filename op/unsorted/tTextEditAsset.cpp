// Unit:      unsorted/tTextEditAsset.cpp
// Functions: 0x006980b0 to 0x006983d0, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tButtonAsset_strings 1	// MATCH-ONLY: the destructor makes no call for the c_00684c00
#include <new>
#include "unsorted/c_00678500_members.h"
#include "Tiger/tStream.h"

// MATCH-ONLY: tAsset.h keeps this member as bytes; its constructor, expanded here, builds the
// members of c_00678500_members.h.
inline c_00678500::c_00678500()
{
	( (c_00678500_members*)this )->c_00678500_members::c_00678500_members();
}

// FUNCTION: STARFLEETOP 0x006980b0
tTextEditAsset::tTextEditAsset()
{
	field_B2 = 0;
	field_B0 = 0;
	field_118.field_30 = 0;
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x006981c0
void *tTextEditAsset::scalar_deleting_destructor( unsigned char flags )
{
	this->tTextEditAsset::~tTextEditAsset();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x006981e0
tTextEditAsset::~tTextEditAsset()
{
}

// FUNCTION: STARFLEETOP 0x00698300
tStream& tTextEditAsset::vfunction5( tStream& s )
{
	tControlAsset::vfunction5( s );
	s << (unsigned short)field_B0 << (unsigned short)field_B2;
	tStream& t = s << field_B4;
	field_DC.fn_0068a4e0( t );
	tStream& u = field_118.fn_00684c90( t );
	// MATCH-ONLY: this writer is spelled out: with operator<< its local shares a stack slot with
	// field_B0's, and the original gives each its own.
	unsigned short v = field_118.field_30;
	unsigned char swap = u.fSwap;
	unsigned short out = v;
	if ( swap )
		out = (unsigned short)( ( v >> 8 ) | ( v << 8 ) );
	u.fn_slot3( &out, 2 );
	return s;
}

// FUNCTION: STARFLEETOP 0x006983d0
tStream& tTextEditAsset::vfunction6( tStream& s )
{
	tControlAsset::vfunction6( s );
	unsigned short* p = (unsigned short*)&field_B0;
	s.fn_slot2( p, 2 );
	if ( s.fSwap )
		*p = (unsigned short)( ( *p >> 8 ) | ( *p << 8 ) );
	++p;	// field_B2
	s.fn_slot2( p, 2 );
	if ( s.fSwap )
		*p = (unsigned short)( ( *p >> 8 ) | ( *p << 8 ) );
	tStream& t = s >> field_B4;
	field_DC.fn_0068a600( t );
	unsigned short* q = (unsigned short*)&field_118.field_30;
	tStream& u = field_118.fn_00684c30( t );
	u.fn_slot2( q, 2 );
	if ( u.fSwap )
		*q = (unsigned short)( ( *q >> 8 ) | ( *q << 8 ) );
	return s;
}
