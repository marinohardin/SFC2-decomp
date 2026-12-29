//	fn_005859e2_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_005859e2_owner_h )
#define fn_005859e2_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0xe0; its name is not known.
class fn_005859e2_owner {
public:
	int fn_005859e2();
	tOptex fAccess;
	char fn_005859e2_pad0[0xe0 - sizeof(tOptex)];
	int fValue;
};

#endif
