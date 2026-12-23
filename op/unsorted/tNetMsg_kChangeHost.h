//	tNetMsg_kChangeHost.h: tNetMsg_kChangeHost, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e660; original file unknown)

#ifndef tNetMsg_kChangeHost_h
#define tNetMsg_kChangeHost_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00459a36) returns the map at 0x008430bc, whose entries are (size, offset):
// 4@4, 4@8, 4@12. What each field means is not known; the types follow the sizes.
struct tNetMsg_kChangeHost: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	int field_0x4;
	int field_0x8;
	int field_0xc;
};

// The map ends at 0x10; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kChangeHost_size_is_0x10[sizeof(tNetMsg_kChangeHost) == 0x10 ? 1 : -1];

#endif	// tNetMsg_kChangeHost_h
