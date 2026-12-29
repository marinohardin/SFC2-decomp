// Unit:      unsorted/tVisGroupAsset_0067ACF0.cpp
// Functions: 0x0067acf0 to 0x0067aef0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// The constructor is inline in unsorted/tVisGroupAsset.h, the destructor in
// unsorted/tVisGroupAsset_dtor.h.
#define DATABASE_RAW_BLOCK_LIST	// MATCH-ONLY: fn_0067aef0_vector.h declares the block vector itself
#include "unsorted/tVisGroupAsset_dtor.h"
#include "Tiger/tStream.h"
#include "unsorted/tGroupCell.h"
#include "unsorted/fn_0067b0b0_owner.h"
#include "unsorted/fn_0067c740_vector.h"
#include "unsorted/fn_0067caf0_Object.h"
#include "unsorted/fn_0067aef0_vector.h"






















































































































// FUNCTION: STARFLEETOP 0x0067aef0
tStream& tVisGroupAsset::vfunction6( tStream& s )
{
	tAsset::vfunction6( s );
	unsigned short* p = (unsigned short*)&field_BC;
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	s >> (fn_0067aef0_vector&)field_5C;
	field_6C.fn_0067f6e0( s );
	return s;
}

// MATCH-ONLY: never called; they make VC6 emit 0x0067acf0 and 0x0067add0, claimed on the inline
// definitions in the headers.
void fn_0067acf0_emit( tVisGroupAsset* p )
{
	p->tVisGroupAsset::tVisGroupAsset();
}

void fn_0067add0_emit( tVisGroupAsset* p )
{
	p->tVisGroupAsset::~tVisGroupAsset();
}
