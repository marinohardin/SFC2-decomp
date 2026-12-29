//	fn_005858b9_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_005858b9_owner_h )
#define fn_005858b9_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0xb4; its name is not known.
class fn_005858b9_owner {
public:
	int fn_005858b9();
	tOptex fAccess;
	char fn_005858b9_pad0[0xb4 - sizeof(tOptex)];
	int fValue;
};

#endif
