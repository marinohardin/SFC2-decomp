//	tNetMsg_kSendDropInPlayerInfo.h: tNetMsg_kSendDropInPlayerInfo, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e610; original file unknown)

#ifndef tNetMsg_kSendDropInPlayerInfo_h
#define tNetMsg_kSendDropInPlayerInfo_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the map at 0x008430d4 holds only its terminator, so the field is never sent;
// 0x00458b0c reads it from the message and passes it to 0x0045a112.
struct tNetMsg_kSendDropInPlayerInfo: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
};

#endif	// tNetMsg_kSendDropInPlayerInfo_h
