//	tAnimatingSprite.h: tAnimatingSprite, as far as the matched code uses it.
// Evidence:  class (the deleting destructor in unsorted/tAnimatingSprite.cpp; original file unknown)

#ifndef tAnimatingSprite_h
#define tAnimatingSprite_h 1

// HYPOTHESIS: only the destructor and the copy constructor are declared; the rest of the class is
// not recovered.
class tAnimatingSprite
{
public:
	tAnimatingSprite( const tAnimatingSprite& other );	// 0x005e1ca9
	virtual ~tAnimatingSprite();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tAnimatingSprite* scalar_deleting_destructor( unsigned char flags );
};

#endif	// tAnimatingSprite_h
