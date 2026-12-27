//	fn_00585a9f_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585a9f_owner_h )
#define fn_00585a9f_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0xfc; its name is not known.
class fn_00585a9f_owner {
public:
	int fn_00585a9f();
	tOptex fAccess;
	char fn_00585a9f_pad0[0xfc - sizeof(tOptex)];
	int fValue;
};

#endif
