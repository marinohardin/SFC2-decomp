//	fn_00585868_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585868_owner_h )
#define fn_00585868_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0xa8; its name is not recovered.
class fn_00585868_owner {
public:
	int fn_00585868();
	tOptex fAccess;
	char fn_00585868_pad0[0xa8 - sizeof(tOptex)];
	int fValue;
};

#endif
