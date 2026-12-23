//	tNetMsg_kReadyToStart.h: tNetMsg_kReadyToStart, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e630; original file unknown)

#ifndef tNetMsg_kReadyToStart_h
#define tNetMsg_kReadyToStart_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00459a30) returns the map at 0x008430b4, whose entries are (size, offset):
// 4@4. What each field means is not known; the types follow the sizes.
struct tNetMsg_kReadyToStart: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	int field_0x4;
};

// The map ends at 8; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kReadyToStart_size_is_0x8[sizeof(tNetMsg_kReadyToStart) == 0x8 ? 1 : -1];

#endif	// tNetMsg_kReadyToStart_h
