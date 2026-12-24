//	unsorted/fn_00585f75_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.

#if !defined( fn_00585f75_owner_h )
#define fn_00585f75_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a 32-bit value at +0x8c; its name is not known.
class fn_00585f75_owner {
public:
	int fn_00585f75();
	tOptex fAccess;
	char fn_00585f75_pad0[0x8c - sizeof(tOptex)];
	int fValue;
};

#endif
