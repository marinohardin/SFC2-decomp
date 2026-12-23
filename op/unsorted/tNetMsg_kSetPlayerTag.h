//	tNetMsg_kSetPlayerTag.h: tNetMsg_kSetPlayerTag, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e690; original file unknown)

#ifndef tNetMsg_kSetPlayerTag_h
#define tNetMsg_kSetPlayerTag_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: two 4-byte fields, from the map at 0x00843074; their names are not known.
struct tNetMsg_kSetPlayerTag: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
};

#endif	// tNetMsg_kSetPlayerTag_h
