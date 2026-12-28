//	tNetMsg_kSetPlayerShipID.h: tNetMsg_kSetPlayerShipID, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e600; original file unknown)

#ifndef tNetMsg_kSetPlayerShipID_h
#define tNetMsg_kSetPlayerShipID_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: two 4-byte fields, from the map at 0x0084303c; their names are not known.
struct tNetMsg_kSetPlayerShipID: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
};

#endif	// tNetMsg_kSetPlayerShipID_h
