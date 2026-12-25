//	tHTMLSegment.h: name from the RTTI; original file unknown.

#ifndef tHTMLSegment_h
#define tHTMLSegment_h 1

#include "Tiger/tstring.h"

struct tPoint;
struct tRect;
class tSurface;

// Vftable 0x007b8858, six slots. HYPOTHESIS: only the slots a unit here needs are declared, with
// guessed argument types; the layout is partly recovered.
class tHTMLSegment
{
public:
	virtual ~tHTMLSegment();
	virtual void vfunction2( int a, int b );	// 0x0068edf0
	virtual void vfunction3( tSurface *surface, tPoint *point, const tRect *area );
	tHTMLSegment *fn_0068ee10(unsigned char flags );

	// HYPOTHESIS: the string is the base's, from tTextSegment's destructor; the members after it
	// are read by the derived segments and may partly belong to them.
	int field_04;
	tString field_08;	// HYPOTHESIS: a text segment's text
	short field_30;
	short field_32;	// HYPOTHESIS: the width; a text segment takes no more text once it is not 0
	short field_34;
	unsigned short field_36;	// HYPOTHESIS: the height (tImageSegment draws that far above the line)
};

// MATCH-ONLY: the original expands this destructor in tTextSegment's destructor; a unit that
// expands it defines THTMLSEGMENT_INLINE_DESTRUCTOR.
#ifdef THTMLSEGMENT_INLINE_DESTRUCTOR
inline tHTMLSegment::~tHTMLSegment()
{
}
#endif

#endif	// tHTMLSegment_h
