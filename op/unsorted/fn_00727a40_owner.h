//	fn_00727a40_owner.h: an object the switch's directories keep by name; class not recovered.

#ifndef fn_00727a40_owner_h
#define fn_00727a40_owner_h 1

#include "Common/BaseTypes.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the owner is unknown. The member at +0x30 is a smart pointer to an object whose
// tRefCount sits at +0xc; that the object is an nSwitch::tAddress is a guess from that offset.
class fn_00727a40_owner
{
public:
	tSmartPtr<nSwitch::tAddress> fn_00727a40();
	// HYPOTHESIS: 0x007276a0 takes the second argument of the directory's slot 21 (0x00722940).
	void fn_007276a0( int32u arg );

	char	pad00[0x30];
	tSmartPtr<nSwitch::tAddress>	m_30;
};

#endif	// fn_00727a40_owner_h
