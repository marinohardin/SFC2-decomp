//	unsorted/fn_005859fd_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.

#if !defined( fn_005859fd_owner_h )
#define fn_005859fd_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0xe4; its name is not known.
class fn_005859fd_owner {
public:
	int fn_005859fd();
	tOptex fAccess;
	char fn_005859fd_pad0[0xe4 - sizeof(tOptex)];
	int fValue;
};

#endif
