// Unit:      unsorted/tAnimatingSprite.cpp
// Functions: 0x005e1c3b to 0x005e1ca9, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tOscillatingAnimationIterator.h"

#include "unsorted/tAnimatingSprite.h"
// The class is in unsorted/tAnimatingSprite.h; empty lines keep the line numbers.







// FUNCTION: STARFLEETOP 0x005e1c3b
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tAnimatingSprite* tAnimatingSprite::scalar_deleting_destructor( unsigned char flags )
{
	this->tAnimatingSprite::~tAnimatingSprite();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
