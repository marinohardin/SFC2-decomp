//	fn_00585dde_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585dde_owner_h )
#define fn_00585dde_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0x4c; its name is not known.
class fn_00585dde_owner {
public:
	int fn_00585dde();
	tOptex fAccess;
	char fn_00585dde_pad0[0x4c - sizeof(tOptex)];
	int fValue;
};

#endif
