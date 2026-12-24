//	tAnimatingSprite.h: tAnimatingSprite, as far as the matched code uses it.
// Evidence:  class (the deleting destructor in unsorted/tAnimatingSprite.cpp; original file unknown)

#ifndef tAnimatingSprite_h
#define tAnimatingSprite_h 1

// HYPOTHESIS: only the destructor and the copy constructor are declared; the rest of the class is
// not recovered.
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tOscillatingAnimationIterator.h"

class tAnimatingSprite
{
public:
	tAnimatingSprite( const tAnimatingSprite& other );	// 0x005e1ca9
	virtual ~tAnimatingSprite();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tAnimatingSprite* scalar_deleting_destructor( unsigned char flags );

private:
	// HYPOTHESIS: the member names, and the vector's element type. The size (0x38) is the
	// element size in unsorted/fn_005EB000.cpp.
	fn_005717f7_vector				field_04;
	tOscillatingAnimationIterator	field_14;
	char							field_28[0x30 - 0x28];
	tAnimationIterator*				field_30;
	char							field_34[0x38 - 0x34];
};

#endif	// tAnimatingSprite_h
