//	fn_005d2b0b_Object.h
//
#if !defined( fn_005d2b0b_Object_h )
#define fn_005d2b0b_Object_h

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: 0x005d2b0b is a member of the object fn_005d27f1 returns, in the form of the three
// declared in unsorted/tObject_005d27f1.h; it is reached through this cast.
class fn_005d2b0b_Object
{
public:
	tSmartPtr<nSwitch::tAddress> fn_005d2b0b();
};

#endif
