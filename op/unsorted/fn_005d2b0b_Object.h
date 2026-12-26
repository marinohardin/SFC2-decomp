//	fn_005d2b0b_Object.h
//
#if !defined( fn_005d2b0b_Object_h )
#define fn_005d2b0b_Object_h

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: the object fn_005d27f1 returns is the tAddressMgr; this name reaches 0x005d2b0b,
// tAddressMgr::GetClockRelayAddress.
class fn_005d2b0b_Object
{
public:
	tSmartPtr<nSwitch::tAddress> fn_005d2b0b() { return ( (tAddressMgr*)this )->GetClockRelayAddress(); }
};

#endif
