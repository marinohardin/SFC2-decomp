// Unit:      unsorted/tTextEditAsset.cpp
// Functions: 0x006980b0 to 0x006983d0, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tButtonAsset_strings 1	// MATCH-ONLY: the destructor makes no call for the c_00684c00
#include <new>
#include "unsorted/c_00678500_members.h"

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
