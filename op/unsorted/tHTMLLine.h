//	tHTMLLine.h: tHTMLLine (RTTI; original file unknown).

#ifndef tHTMLLine_h
#define tHTMLLine_h 1

#include <vector>

struct tPoint;
struct tRect;
class tSurface;
class tString;

// Vftable 0x007b8810, ten slots; 4 and 9 are pure. HYPOTHESIS: the types, from the shared bodies'
// results and stack clean-up and from tParagraphBreak's overrides.
class tHTMLLine
{
public:
	virtual ~tHTMLLine();
	virtual bool vfunction2();	// 0x00673900: returns false
	virtual bool vfunction3();	// 0x00673940: returns true
	virtual void vfunction4( short a );	// 0x006d1e40: empty; short, as 0x0068dff0 passes one
	virtual void vfunction5( tSurface *surface, tPoint *point, const tRect *area, bool whole ) = 0;
	virtual short vfunction6( tPoint point );	// 0x0068eec0: returns 0
	virtual int vfunction7( const tString &a );	// 0x0068eed0: returns -1
	virtual void vfunction8( int a );	// 0x006d1e40: empty
	// 0x0068eee0: empty. The third argument is a string: tTextLine's 0x0068bfd0 empties it.
	// MATCH-ONLY: 0x0068d900 passes the second as a short, the link's type; tTextLine's claimed body
	// is declared with an int, so only the unit that makes the call asks for the short.
#ifdef THTMLLINE_SHORT_LINK
	virtual void vfunction9( int a, short b, tString &c );
#else
	virtual void vfunction9( int a, int b, tString &c );
#endif
	virtual void vfunction10( std::vector<tHTMLLine*> *lines, unsigned int width ) = 0;
	// MATCH-ONLY: the deleting destructor spelled out (unsorted/tHTMLLine.cpp).
	tHTMLLine *fn_0068eef0( unsigned char flags );
#ifdef THTMLLINE_COMMON_MEMBERS
	// HYPOTHESIS: the three members every line class starts with are the base's, and its inline
	// constructor clears them: read from what else the compiler still expands in 0x0068db60 and
	// 0x0068e030. MATCH-ONLY: tTextLine's claimed constructor names the first as its own member, so
	// only the units that make a break ask for them here.
	tHTMLLine() : field_04( 0 ), field_06( 0 ), field_08( 0 ) {}

	char field_04;
	unsigned short field_06;	// HYPOTHESIS: the height
	unsigned short field_08;	// HYPOTHESIS: the width
#endif
};

// MATCH-ONLY: the original expands the empty destructor in tHTMLLine's deleting destructor and in
// tTextLine's destructor, while tRulerBreak's deleting destructor calls it out of line; a unit
// that expands it defines THTMLLINE_INLINE_DESTRUCTOR.
#ifdef THTMLLINE_INLINE_DESTRUCTOR
// FUNCTION: STARFLEETOP 0x0068eeb0
inline tHTMLLine::~tHTMLLine()
{
}
#endif

#endif	// tHTMLLine_h
