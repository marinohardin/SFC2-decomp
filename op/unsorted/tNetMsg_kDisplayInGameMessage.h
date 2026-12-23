//	tNetMsg_kDisplayInGameMessage.h: tNetMsg_kDisplayInGameMessage, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007b04d0; original file unknown)

#ifndef tNetMsg_kDisplayInGameMessage_h
#define tNetMsg_kDisplayInGameMessage_h 1

#include "Tiger/tstring.h"
#include "Source/network/NetMsgClass.h"

// mGetMap is 0x0052bde0 (the map at 0x008598f8).
// HYPOTHESIS: the fields are the ones 0x0053080e stores; the map has not been read.
struct tNetMsg_kDisplayInGameMessage: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	tString fField4;
	int fField2C;
	int fField30;
};

#endif	// tNetMsg_kDisplayInGameMessage_h
