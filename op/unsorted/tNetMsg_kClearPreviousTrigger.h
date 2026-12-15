//	tNetMsg_kClearPreviousTrigger.h: tNetMsg_kClearPreviousTrigger, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cbec; original file unknown)

#ifndef tNetMsg_kClearPreviousTrigger_h
#define tNetMsg_kClearPreviousTrigger_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00442ea9) returns the map at 0x00840a94. HYPOTHESIS: the fields and the size are
// not known yet; the map's (size, offset) entries decide them, so none is declared and no size
// is checked.
struct tNetMsg_kClearPreviousTrigger: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif	// tNetMsg_kClearPreviousTrigger_h
