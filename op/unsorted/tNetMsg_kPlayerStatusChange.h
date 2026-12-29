//	tNetMsg_kPlayerStatusChange.h: tNetMsg_kPlayerStatusChange, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007b04b0; original file unknown)

#ifndef tNetMsg_kPlayerStatusChange_h
#define tNetMsg_kPlayerStatusChange_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the fields are the ones 0x0052b327 reads; the map has not been read.
struct tNetMsg_kPlayerStatusChange: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;	// the mission's result as flags
	int fField8;
	int fFieldC;
	int fField10;
};

#endif	// tNetMsg_kPlayerStatusChange_h
