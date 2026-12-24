// Unit:      unsorted/tTextEditAsset.cpp
// Functions: 0x006980b0 to 0x006983d0, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tAsset.h"

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x006981c0
void *tTextEditAsset::scalar_deleting_destructor( unsigned char flags )
{
	this->tTextEditAsset::~tTextEditAsset();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
