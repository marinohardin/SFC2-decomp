//	tHTMLSegment.h: name from the RTTI; original file unknown.

#ifndef tHTMLSegment_h
#define tHTMLSegment_h 1

#include "Tiger/tstring.h"

struct tPoint;
struct tRect;
class tSurface;
class tTextSegment;

// Vftable 0x007b8858, six slots. HYPOTHESIS: only the slots a unit here needs are declared, with
// guessed argument types; the layout is partly recovered.
class tHTMLSegment
{
public:
#ifdef THTMLSEGMENT_INLINE_CONSTRUCTOR
	tHTMLSegment();
#endif
	virtual ~tHTMLSegment();
	virtual void vfunction2( int a, short b );	// 0x0068edf0
	virtual void vfunction3( tSurface *surface, tPoint *point, const tRect *area );
	virtual void vfunction4();	// HYPOTHESIS: nothing rebuilt calls it; its types are not known
	// HYPOTHESIS: two ways to break the segment at a width, as 0x0068c4a0 calls them: they return
	// the part that fits (or 0) and set the flag when the line can be broken here.
	virtual tTextSegment *vfunction5( int width, bool *broken );
	virtual tTextSegment *vfunction6( int width, bool *broken );
	// HYPOTHESIS: 0x0068c7e0 asks it of each segment of a line until one does not return 0; the
	// class is the one the caller's vector gives.
	short fn_0068c8e0( tPoint point, unsigned short base, short *offset );
	tHTMLSegment *fn_0068ee10(unsigned char flags );

	// HYPOTHESIS: the string is the base's, from tTextSegment's destructor; the members after it
	// are read by the derived segments and may partly belong to them.
	short field_04;	// HYPOTHESIS: the link the segment belongs to, which 0x0068e560 copies from the page
	tString field_08;	// HYPOTHESIS: a text segment's text
	short field_30;
	unsigned short field_32;	// HYPOTHESIS: the width; a text segment takes no more text once it is not 0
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

// MATCH-ONLY: the original expands this constructor in tTextSegment's constructor; a unit that
// expands it defines THTMLSEGMENT_INLINE_CONSTRUCTOR.
#ifdef THTMLSEGMENT_INLINE_CONSTRUCTOR
inline tHTMLSegment::tHTMLSegment()
{
	field_04 = 0;
	field_30 = field_32 = field_34 = field_36 = 0;
}
#endif

#endif	// tHTMLSegment_h
