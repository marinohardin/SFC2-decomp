//	tNetMsg_kGetPercentAtMark_Trigger.h: tNetMsg_kGetPercentAtMark_Trigger, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cbfc; original file unknown)

#ifndef tNetMsg_kGetPercentAtMark_Trigger_h
#define tNetMsg_kGetPercentAtMark_Trigger_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00442ea3) returns the map at 0x00840a84. HYPOTHESIS: the fields and the size are
// not known yet; the map's (size, offset) entries decide them, so none is declared and no size
// is checked.
struct tNetMsg_kGetPercentAtMark_Trigger: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif	// tNetMsg_kGetPercentAtMark_Trigger_h
