//	tNetMsg_kRejectPlayer.h: tNetMsg_kRejectPlayer, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007986bc; original file unknown)

#ifndef tNetMsg_kRejectPlayer_h
#define tNetMsg_kRejectPlayer_h 1

#include "Source/network/NetMsgClass.h"
#include "Tiger/tstring.h"

// mGetMap (0x0043385d) returns the map at 0x0083ef90, whose one entry is a tString at +0x4.
struct tNetMsg_kRejectPlayer: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	tString fField4;
};

#endif	// tNetMsg_kRejectPlayer_h
