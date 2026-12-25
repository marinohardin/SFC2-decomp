//	tStaticText.h: tStaticText, a text shown on the screen.
// Evidence:  class (RTTI: type descriptor 0x00883608, vftable 0x007b8674; original file unknown)

#ifndef tStaticText_h
#define tStaticText_h 1

#include "unsorted/tVisObject.h"

class fn_0068a440_Object;

// HYPOTHESIS: the base: 0x00686220 sets the rectangle at +0x34 and hands the object to slot 5 as a
// child. The size is the one 0x00686220 allocates; the members are not known.
class tStaticText : public tVisObject
{
public:
	tStaticText();	// 0x0068a840
	virtual ~tStaticText();
	tStaticText *scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: takes the text to show, with its font and colours, as 0x00686220 calls it.
	void fn_0068ab30( const fn_0068a440_Object &text );

	unsigned char field_64[ 0x110 - 0x64 ];
};

typedef char tStaticText_size_is_0x110[ sizeof( tStaticText ) == 0x110 ? 1 : -1 ];

#endif	// tStaticText_h
