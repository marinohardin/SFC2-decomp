//	unsorted/fn_00585b9a_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.

#if !defined( fn_00585b9a_owner_h )
#define fn_00585b9a_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a float at +0x15c; its name is not known.
class fn_00585b9a_owner {
public:
	float fn_00585b9a();
	tOptex fAccess;
	char fn_00585b9a_pad0[0x15c - sizeof(tOptex)];
	float fValue;
};

#endif
