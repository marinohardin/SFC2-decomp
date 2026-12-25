//	tScrollRange.h: name from the RTTI; original file unknown.

#ifndef tScrollRange_h
#define tScrollRange_h 1

#include "unsorted/tValueBase.h"

// HYPOTHESIS: tScrollRange is a tValueBase that adds nothing its destructor has to release.
class tScrollRange : public tValueBase
{
public:
	tScrollRange *fn_00687480( unsigned char flags );

	// HYPOTHESIS: tScrollBox holds two of these 0x2c bytes apart (0x006874c0); what fills the
	// rest is not known.
	char m18[0x2c - 0x18];
};

#endif	// tScrollRange_h
