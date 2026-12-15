//	tNetMsg_kAddItemToStores.h: tNetMsg_kAddItemToStores, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cb7c; original file unknown)

#ifndef tNetMsg_kAddItemToStores_h
#define tNetMsg_kAddItemToStores_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f49) returns the map at 0x008408c8. HYPOTHESIS: the fields and the size are
// not known yet; the map's (size, offset) entries decide them, so none is declared and no size
// is checked.
struct tNetMsg_kAddItemToStores: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif	// tNetMsg_kAddItemToStores_h
