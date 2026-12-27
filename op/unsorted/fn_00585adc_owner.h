//	fn_00585adc_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585adc_owner_h )
#define fn_00585adc_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding a float at +0x108; its name is not known.
class fn_00585adc_owner {
public:
	float fn_00585adc();
	tOptex fAccess;
	char fn_00585adc_pad0[0x108 - sizeof(tOptex)];
	float fValue;
};

#endif
