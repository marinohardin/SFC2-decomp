//	unsorted/fn_00585fab_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.

#if !defined( fn_00585fab_owner_h )
#define fn_00585fab_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a 32-bit value at +0x94; its name is not known.
class fn_00585fab_owner {
public:
	int fn_00585fab();
	tOptex fAccess;
	char fn_00585fab_pad0[0x94 - sizeof(tOptex)];
	int fValue;
};

#endif
