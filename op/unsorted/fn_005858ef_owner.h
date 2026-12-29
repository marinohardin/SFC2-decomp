//	fn_005858ef_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_005858ef_owner_h )
#define fn_005858ef_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0xbc; its name is not known.
class fn_005858ef_owner {
public:
	int fn_005858ef();
	tOptex fAccess;
	char fn_005858ef_pad0[0xbc - sizeof(tOptex)];
	int fValue;
};

#endif
