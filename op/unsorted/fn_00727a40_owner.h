//	fn_00727a40_owner.h: an object the switch's directories keep by name; class not recovered.

#ifndef fn_00727a40_owner_h
#define fn_00727a40_owner_h 1

#include "Common/BaseTypes.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/nSwitch__tAddress.h"

#include <map>

// HYPOTHESIS: the owner is unknown. The member at +0x30 is a smart pointer to an object whose
// tRefCount sits at +0xc; that the object is an nSwitch::tAddress is a guess from that offset.
class fn_00727a40_owner
{
public:
	// HYPOTHESIS: the key's type; the tree 0x00722c20 walks has 0x48-byte addresses at +0x10 of
	// its nodes, after a 4-byte key.
	typedef std::map< int32u, nSwitch::tAddress > iAddresses;

	// 0x007273e0, called on the 0x4c bytes the directory's slot 26 (0x00728b90) allocates.
	fn_00727a40_owner();
	tSmartPtr<nSwitch::tAddress> fn_00727a40();
	// HYPOTHESIS: 0x007276a0 takes the second argument of the directory's slot 21 (0x00722940).
	void fn_007276a0( int32u arg );
	// HYPOTHESIS: 0x00727890 takes the argument of the directory's slot 22 (0x007299b0).
	void fn_00727890( int32u arg );
	// HYPOTHESIS: 0x00727a70 locks a map of addresses and returns the access pointer.
	tSingleAccessWrapper< iAddresses >::iPtr fn_00727a70();

	char	pad00[0x30];
	tSmartPtr<nSwitch::tAddress>	m_30;
	// HYPOTHESIS: members not recovered; the size is the allocation's (0x00728c55).
	char	pad34[0x4c - 0x34];
};

#endif	// fn_00727a40_owner_h
