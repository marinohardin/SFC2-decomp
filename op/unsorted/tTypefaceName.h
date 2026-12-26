//	tTypefaceName.h: tTypefaceName, a typeface number and its name.

#ifndef tTypefaceName_h
#define tTypefaceName_h 1

#include "Tiger/tstring.h"

// HYPOTHESIS: the layout is read from the constructor, which builds only a tString at +0x04;
// the member names are offsets. The 56-entry table that tFontMgr::mGetTypefacebyName scans
// (Tiger/tFontmgr.cpp) has the same shape and is probably an array of this class.
class tTypefaceName
{
	public:
		tTypefaceName();

		long	field_0;
		tString	field_4;
};

#endif	// tTypefaceName_h
