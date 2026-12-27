//	tTypefaceName.h: tTypefaceName, a typeface number and its name.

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
		// MATCH-ONLY: 0x006210f0, the body ~tgVolume is claimed on; declared, so that no unit emits a copy of it.
		~tTypefaceName();

		long	field_0;
		tString	field_4;
};

#endif	// tTypefaceName_h
