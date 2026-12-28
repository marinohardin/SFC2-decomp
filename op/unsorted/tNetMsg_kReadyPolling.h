//	tNetMsg_kReadyPolling.h: tNetMsg_kReadyPolling, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e620; original file unknown)

#ifndef tNetMsg_kReadyPolling_h
#define tNetMsg_kReadyPolling_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: one 4-byte field, from the map at 0x008430cc; its type and name are not known.
struct tNetMsg_kReadyPolling: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
};

#endif	// tNetMsg_kReadyPolling_h
