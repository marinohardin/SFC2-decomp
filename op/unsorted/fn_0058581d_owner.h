//	fn_0058581d_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_0058581d_owner_h )
#define fn_0058581d_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0x28; its name is not recovered.
class fn_0058581d_owner {
public:
	int fn_0058581d();
	tOptex fAccess;
	char fn_0058581d_pad0[0x28 - sizeof(tOptex)];
	int fValue;
};

#endif
