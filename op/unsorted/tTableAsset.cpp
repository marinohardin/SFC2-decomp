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

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// HYPOTHESIS: the callee 0x00689740 is the class's implicit destructor: it repeats tAsset's own
// (0x00677ca0) and stores no vtable of its own.
// FUNCTION: STARFLEETOP 0x00689720
tTableAsset *tTableAsset::scalar_deleting_destructor( unsigned char flags )
{
	this->tTableAsset::~tTableAsset();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
