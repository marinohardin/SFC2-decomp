//	tNetMsg_kGetItemAmountFromStoresAtMark.h: tNetMsg_kGetItemAmountFromStoresAtMark, a network
//	message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cbac; original file unknown)

#ifndef tNetMsg_kGetItemAmountFromStoresAtMark_h
#define tNetMsg_kGetItemAmountFromStoresAtMark_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f5b) returns the map at 0x008408f8. HYPOTHESIS: the fields and the size are
// not known yet; the map's (size, offset) entries decide them, so none is declared and no size
// is checked.
struct tNetMsg_kGetItemAmountFromStoresAtMark: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif	// tNetMsg_kGetItemAmountFromStoresAtMark_h
