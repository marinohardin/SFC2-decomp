//	tSliderThumb.h: tSliderThumb, the thumb of a slider.
// Evidence:  class (RTTI: type descriptor 0x00883538, vftable 0x007b83d8; original file unknown)

#ifndef tSliderThumb_h
#define tSliderThumb_h 1

#include "unsorted/tControl.h"

// HYPOTHESIS: tSliderThumb is a tControl, and 0x00687a70, which the symbol table lists as
// tControl::~tControl (a name it gives two addresses), is its own destructor.
class tSliderThumb : public tControl
{
public:
	tSliderThumb();	// 0x00687a30
	virtual ~tSliderThumb();
	tSliderThumb *fn_00687a50( unsigned char flags );
	tRect fn_00687af0();
	void fn_00687b60( int which );
	// HYPOTHESIS: a member of tSliderThumb: it calls slot 47, the first past tControl's, for a
	// rectangle and holds the position given inside it.
	void fn_006878c0( int *x, int *y );
	// HYPOTHESIS: slots 47 and 48; their bodies are claimed as fn_00687af0 and fn_00687b60.
	virtual tRect vfunction48();
	virtual void vfunction49( int which );

	// HYPOTHESIS: the meaning of these is not known; tDragBar::fn_004bfde4 allocates 0xec bytes.
	int field_e4;
	int field_e8;
};

typedef char tSliderThumb_size_is_0xec[ sizeof( tSliderThumb ) == 0xec ? 1 : -1 ];

#endif	// tSliderThumb_h
