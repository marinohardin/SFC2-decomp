//	tTypefaceName.h: tTypefaceName, a typeface number and its name.
// Evidence:  class (original file unknown)

#ifndef tTypefaceName_h
#define tTypefaceName_h 1

#include "Tiger/tstring.h"

// HYPOTHESIS: the layout is read from the constructor, which builds only a tString at +0x04;
// the member names are offsets. It is the entry of the 56-entry table at 0x00c681f0
// (0x00670220 constructs it with this constructor).
class tTypefaceName
{
	public:
		tTypefaceName();

		long	field_0;
		tString	field_4;
};

#endif
