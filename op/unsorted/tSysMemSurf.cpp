//	tSysMemSurf.cpp: tSysMemSurf members (original file unknown).

#include "unsorted/tSysMemSurf.h"

// FUNCTION: STARFLEETOP 0x006a2ac0
unsigned char tSysMemSurf::mLock()
{
	if (!field_58) {
		return 0;
	}

	field_54++;
	return 1;
}
