//	tScrollRange.h: name from the RTTI; original file unknown.

#ifndef tScrollRange_h
#define tScrollRange_h 1

#include "unsorted/tValueBase.h"

// HYPOTHESIS: tScrollRange is a tValueBase that adds nothing its destructor has to release.
class tScrollRange : public tValueBase
{
public:
	tScrollRange *fn_00687480( unsigned char flags );
};

#endif	// tScrollRange_h
