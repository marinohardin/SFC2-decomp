//	fn_0058595b_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_0058595b_owner_h )
#define fn_0058595b_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0xcc; its name is not known.
class fn_0058595b_owner {
public:
	int fn_0058595b();
	tOptex fAccess;
	char fn_0058595b_pad0[0xcc - sizeof(tOptex)];
	int fValue;
};

#endif
