//	unsorted/fn_00585718_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585718_owner_h )
#define fn_00585718_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a long at +0x1a4; its name is not recovered.
class fn_00585718_owner {
public:
	long fn_00585718();
	tOptex fAccess;
	char fn_00585718_pad0[0x1a4 - sizeof(tOptex)];
	long fValue;
};

#endif
