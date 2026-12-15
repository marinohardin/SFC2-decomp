//	tNetMsg_kSetPlayerFleetInfo.h: tNetMsg_kSetPlayerFleetInfo, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e6a0; original file unknown)

#ifndef tNetMsg_kSetPlayerFleetInfo_h
#define tNetMsg_kSetPlayerFleetInfo_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00459a2a) returns the map at 0x008430a4. HYPOTHESIS: the fields and the size are
// not known yet; the map's (size, offset) entries decide them, so none is declared and no size
// is checked.
struct tNetMsg_kSetPlayerFleetInfo: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif	// tNetMsg_kSetPlayerFleetInfo_h
