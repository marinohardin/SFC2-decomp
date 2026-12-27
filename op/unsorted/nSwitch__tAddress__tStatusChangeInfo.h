//	nSwitch__tAddress__tStatusChangeInfo.h
//
//	What an address hands to the callbacks for its status changes. Name from RTTI.
//
#if !defined( nSwitch__tAddress__tStatusChangeInfo_h )
#define nSwitch__tAddress__tStatusChangeInfo_h

#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: 12 bytes, a smart pointer to the address and two dwords (0x0057e0d4); member
// names and meanings are not recovered.
namespace nSwitch { class tAddress::tStatusChangeInfo
	{
	public:
		tStatusChangeInfo();	// 0x00716a10, which 0x007176f0 calls on a new object
		tSmartPtr<tAddress> field_0;
		int32 field_4;
		int32 field_8;
	};
}

#endif
