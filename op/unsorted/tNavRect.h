//	tNavRect.h: name from the RTTI; original file unknown.

#ifndef tNavRect_h
#define tNavRect_h 1

#include "unsorted/tDragObject.h"

// HYPOTHESIS: tNavRect is a tDragObject (0x00688f90 allocates 0xec bytes for it), and 0x00689060,
// which the symbol table lists as tControl::~tControl (a name it gives two addresses), is its own
// destructor.
class tNavRect : public tDragObject
{
public:
	virtual ~tNavRect();
	tNavRect *fn_00689040( unsigned char flags );
	virtual void vfunction8( const tRect *area );	// 0x00688e40
	virtual void *vfunction41();	// 0x00689030
	virtual void vfunction49( int which );	// 0x00688f10
	// HYPOTHESIS: the parent's rectangle, its right and bottom less this one's width and height.
	tRect fn_00688dd0();
};

#endif	// tNavRect_h
