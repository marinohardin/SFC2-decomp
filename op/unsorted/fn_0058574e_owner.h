//	unsorted/fn_0058574e_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_0058574e_owner_h )
#define fn_0058574e_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a long at +0x1ac; its name is not recovered.
class fn_0058574e_owner {
public:
	long fn_0058574e();
	tOptex fAccess;
	char fn_0058574e_pad0[0x1ac - sizeof(tOptex)];
	long fValue;
};

#endif
