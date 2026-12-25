//	tParagraphBreak.h: name and base from the exe's RTTI, vftable 0x007b8898.

#ifndef tParagraphBreak_h
#define tParagraphBreak_h 1

#include "unsorted/tHTMLLine.h"

// No destructor is declared: slot 0 (0x0068e3d0) is the deleting destructor the linker shares with
// tRulerBreak, which calls tHTMLLine's directly.
class tParagraphBreak : public tHTMLLine
{
public:
	virtual void vfunction5( tSurface *surface, tPoint *point, const tRect *area, bool whole );	// 0x0068dd10: adds +0x6 to the point's y
	virtual void vfunction10( std::vector<tHTMLLine*> *lines, unsigned int width );	// 0x0068dd20: appends this

protected:
	short field_04;	// HYPOTHESIS: nothing rebuilt reads it
	short field_06;
};

#endif	// tParagraphBreak_h
