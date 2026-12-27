//	fn_005859c7_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_005859c7_owner_h )
#define fn_005859c7_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0xdc; its name is not known.
class fn_005859c7_owner {
public:
	int fn_005859c7();
	tOptex fAccess;
	char fn_005859c7_pad0[0xdc - sizeof(tOptex)];
	int fValue;
};

#endif
