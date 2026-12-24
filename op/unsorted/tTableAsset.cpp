#include "unsorted/tAsset.h"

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

#pragma inline_depth( 0 )	// MATCH-ONLY: the original calls this inline destructor
// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00689720
tTableAsset *tTableAsset::scalar_deleting_destructor( unsigned char flags )
{
	this->tAsset::~tAsset();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth()
