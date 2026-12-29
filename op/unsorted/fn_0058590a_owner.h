//	fn_0058590a_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_0058590a_owner_h )
#define fn_0058590a_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0xc0; its name is not known.
class fn_0058590a_owner {
public:
	int fn_0058590a();
	tOptex fAccess;
	char fn_0058590a_pad0[0xc0 - sizeof(tOptex)];
	int fValue;
};

#endif
