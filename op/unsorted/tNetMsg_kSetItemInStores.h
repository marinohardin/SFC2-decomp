//	tNetMsg_kSetItemInStores.h: tNetMsg_kSetItemInStores, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cb8c; original file unknown)

#ifndef tNetMsg_kSetItemInStores_h
#define tNetMsg_kSetItemInStores_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f4f) returns the map at 0x008408d8. HYPOTHESIS: the fields and the size are
// not known yet; the map's (size, offset) entries decide them, so none is declared and no size
// is checked.
struct tNetMsg_kSetItemInStores: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif	// tNetMsg_kSetItemInStores_h
