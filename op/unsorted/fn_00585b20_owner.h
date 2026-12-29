//	fn_00585b20_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585b20_owner_h )
#define fn_00585b20_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a float at +0x110; its name is not known.
class fn_00585b20_owner {
public:
	float fn_00585b20();
	tOptex fAccess;
	char fn_00585b20_pad0[0x110 - sizeof(tOptex)];
	float fValue;
};

#endif
