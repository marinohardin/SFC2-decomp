//	unsorted/fn_00585ee6_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.

#if !defined( fn_00585ee6_owner_h )
#define fn_00585ee6_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a float at +0x78; its name is not known.
class fn_00585ee6_owner {
public:
	float fn_00585ee6();
	tOptex fAccess;
	char fn_00585ee6_pad0[0x78 - sizeof(tOptex)];
	float fValue;
};

#endif
