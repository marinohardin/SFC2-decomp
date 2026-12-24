//	unsorted/fn_005856fd_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.

#if !defined( fn_005856fd_owner_h )
#define fn_005856fd_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x4 guarding a long at +0x1b0; its name is not recovered.
class fn_005856fd_owner {
public:
	long fn_005856fd();
	tOptex fAccess;
	char fn_005856fd_pad0[0x1b0 - sizeof(tOptex)];
	long fValue;
};

#endif
