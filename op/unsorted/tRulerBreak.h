//	tRulerBreak.h: name from the RTTI; original file unknown.

#ifndef tRulerBreak_h
#define tRulerBreak_h 1

#include "unsorted/tHTMLLine.h"

// HYPOTHESIS: derives from tHTMLLine and adds nothing its destructor has to release.
class tRulerBreak : public tHTMLLine
{
public:
	tRulerBreak *fn_0068e3d0( unsigned char flags );
};

#endif	// tRulerBreak_h
