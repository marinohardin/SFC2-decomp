//	tNetMsg_kSetShipPlayerControlled.h: tNetMsg_kSetShipPlayerControlled, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007b0450; original file unknown)

#ifndef tNetMsg_kSetShipPlayerControlled_h
#define tNetMsg_kSetShipPlayerControlled_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the field is the one 0x0052b327 reads; the map has not been read.
struct tNetMsg_kSetShipPlayerControlled: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;	// a ship's ID
};

#endif	// tNetMsg_kSetShipPlayerControlled_h
