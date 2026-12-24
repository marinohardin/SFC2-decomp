//	unsorted/fn_00585e6e_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.

#if !defined( fn_00585e6e_owner_h )
#define fn_00585e6e_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0x64; its name is not known.
class fn_00585e6e_owner {
public:
	int fn_00585e6e();
	tOptex fAccess;
	char fn_00585e6e_pad0[0x64 - sizeof(tOptex)];
	int fValue;
};

#endif
