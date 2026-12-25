//	tRulerBreak.h: name from the RTTI; original file unknown.

#ifndef tRulerBreak_h
#define tRulerBreak_h 1

#include "unsorted/tHTMLLine.h"

// HYPOTHESIS: derives from tHTMLLine and adds nothing its destructor has to release.
class tRulerBreak : public tHTMLLine
{
public:
	virtual void vfunction10( std::vector<tHTMLLine*> *lines, unsigned int width );	// 0x0068e200: sets the width, appends this
	// 0x0068bac0: draws the ruler at the point and moves the point down.
	void fn_0068bac0( tSurface *surface, tPoint *point, const tRect *area, bool whole );
	tRulerBreak *fn_0068e3d0( unsigned char flags );

protected:
	short field_04;	// HYPOTHESIS: nothing rebuilt reads it
	short field_06;	// HYPOTHESIS: nothing rebuilt reads it
	unsigned short field_08;	// HYPOTHESIS: the ruler's width
	short field_0a;	// HYPOTHESIS: nothing rebuilt reads it
	unsigned short field_0c;	// HYPOTHESIS: the width as a percentage of the page's
};

#endif	// tRulerBreak_h
