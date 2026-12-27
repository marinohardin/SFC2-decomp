//	fn_0058584d_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_0058584d_owner_h )
#define fn_0058584d_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex guarding an int at +0xa4; its name and the optex offset are not recovered.
class fn_0058584d_owner {
public:
	int fn_0058584d();
	tOptex fAccess;
	char fn_0058584d_pad0[0xa4 - sizeof(tOptex)];
	int fValue;
};

#endif
