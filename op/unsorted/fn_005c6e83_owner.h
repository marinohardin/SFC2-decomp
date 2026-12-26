//	unsorted/fn_005c6e83_owner.h
//
//	The function of this class is in unsorted/fn_005C68CE.cpp.

#if !defined( fn_005c6e83_owner_h )
#define fn_005c6e83_owner_h

#include "unsorted/tCurrentTime.h"

// HYPOTHESIS: the owner is unknown; it returns a copy of the clock position at +0x100.
class fn_005c6e83_owner
{
public:
	tCurrentTime fn_005c6e83();

	char			pad00[0x100];
	tCurrentTime	m_100;
};

#endif
