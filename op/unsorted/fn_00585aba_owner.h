//	fn_00585aba_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585aba_owner_h )
#define fn_00585aba_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a float at +0x104; its name is not known.
class fn_00585aba_owner {
public:
	float fn_00585aba();
	tOptex fAccess;
	char fn_00585aba_pad0[0x104 - sizeof(tOptex)];
	float fValue;
};

#endif
