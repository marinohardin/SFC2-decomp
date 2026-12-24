//	unsorted/fn_005857e7_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.

#if !defined( fn_005857e7_owner_h )
#define fn_005857e7_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0x100; its name is not recovered.
class fn_005857e7_owner {
public:
	int fn_005857e7();
	tOptex fAccess;
	char fn_005857e7_pad0[0x100 - sizeof(tOptex)];
	int fValue;
};

#endif
