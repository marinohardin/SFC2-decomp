//	fn_005857c5_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_005857c5_owner_h )
#define fn_005857c5_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a float at +0x180; its name is not recovered.
class fn_005857c5_owner {
public:
	float fn_005857c5();
	tOptex fAccess;
	char fn_005857c5_pad0[0x180 - sizeof(tOptex)];
	float fValue;
};

#endif
