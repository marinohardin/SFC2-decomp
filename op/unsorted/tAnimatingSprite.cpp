// Unit:      unsorted/tAnimatingSprite.cpp
// Functions: 0x005e1c3b to 0x005e1ca9, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tOscillatingAnimationIterator.h"

// HYPOTHESIS: only the destructor is declared; the rest of the class is not recovered.
class tAnimatingSprite
{
public:
	virtual ~tAnimatingSprite();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tAnimatingSprite* scalar_deleting_destructor( unsigned char flags );
};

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
