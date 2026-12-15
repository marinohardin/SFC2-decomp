//	tNetMsg_kClearPreviousStoresTrigger.h: tNetMsg_kClearPreviousStoresTrigger, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cbbc; original file unknown)

#ifndef tNetMsg_kClearPreviousStoresTrigger_h
#define tNetMsg_kClearPreviousStoresTrigger_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f61) returns the map at 0x00840908. HYPOTHESIS: the fields and the size are
// not known yet; the map's (size, offset) entries decide them, so none is declared and no size
// is checked.
struct tNetMsg_kClearPreviousStoresTrigger: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif	// tNetMsg_kClearPreviousStoresTrigger_h
