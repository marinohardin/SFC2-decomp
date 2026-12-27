//	tSurface.h: tSurface, a surface of pixels the visual objects draw on.
// Evidence:  class (the SDK names it; original file unknown)

#ifndef tSurface_h
#define tSurface_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: a surface of pixels the size of its rectangle; the layout is read from the
// constructor (0x00675080).
class tSurface : public tObjBase
{
public:
	tSurface( short x, short y, int width, int height, int a, unsigned char b, unsigned char c );
	tSurface( void *pixels, short x, short y, short width, short height, int a, unsigned char b, unsigned char c );
	virtual ~tSurface();
	virtual void vfunction8( const tRect *area );
	bool fn_00675280( c_tScrollBar_FieldA8 *image, int x, int y, const tRect *area, int a, int b );
	bool fn_00675470( int color, const tRect *rect, unsigned char frame, int a, int b );
	bool fn_006755b0( int color, const tRect *rect, const tRect *inner, unsigned char frame, int a, int b );
	// HYPOTHESIS: 0x006757f0 draws a line between two points in a colour, of a width, clipped
	// to a rectangle when one is given.
	bool fn_006757f0( int color, int x1, int y1, int x2, int y2, int a, const tRect *clip );
	// HYPOTHESIS: 0x006927e0 draws a text at a position, in a colour and a font, clipped to the
	// area when one is given.
	bool fn_006927e0( int x, int y, int color, int font, const unsigned short *text, const tRect *area );

	// HYPOTHESIS: 0x00692950 draws a text in a rectangle, in a colour and a font.
	bool fn_00692950( const tRect *rect, int color, int font, const unsigned short *text, const tRect *area );

#if defined( fn_00692000_cpp ) || defined( fn_0068A000_cpp )	// MATCH-ONLY: seen by these two units alone, so that no other unit's code changes
	// HYPOTHESIS: 0x00692b40 does the same, starting at an offset inside the rectangle; 0x0068a700 passes 0 for both.
	bool fn_00692b40( const tRect *rect, int dx, int dy, int color, int font, const unsigned short *text, const tRect *area );
#endif

	void *field_60;
	tRect field_64;
	tPoint field_6C;
	int field_70;
	unsigned char field_74;
	unsigned char field_75;
	unsigned char field_76;
};

#endif	// tSurface_h
