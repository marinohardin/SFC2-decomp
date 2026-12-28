//	fn_005857a3_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_005857a3_owner_h )
#define fn_005857a3_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a float at +0x17c; its name is not recovered.
class fn_005857a3_owner {
public:
	float fn_005857a3();
	tOptex fAccess;
	char fn_005857a3_pad0[0x17c - sizeof(tOptex)];
	float fValue;
};

#endif
