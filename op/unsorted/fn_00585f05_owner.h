//	unsorted/fn_00585f05_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.

#if !defined( fn_00585f05_owner_h )
#define fn_00585f05_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a float at +0x7c; its name is not known.
class fn_00585f05_owner {
public:
	float fn_00585f05();
	tOptex fAccess;
	char fn_00585f05_pad0[0x7c - sizeof(tOptex)];
	float fValue;
};

#endif
