//	fn_00585769_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585769_owner_h )
#define fn_00585769_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a long at +0x30; its name is not recovered.
class fn_00585769_owner {
public:
	long fn_00585769();
	tOptex fAccess;
	char fn_00585769_pad0[0x30 - sizeof(tOptex)];
	long fValue;
};

#endif
