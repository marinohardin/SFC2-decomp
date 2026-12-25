// Unit:      unsorted/tTextEditAsset.cpp
// Functions: 0x006980b0 to 0x006983d0, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/c_00678500_members.h"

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
