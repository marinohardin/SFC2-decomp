//	tNetMsg_kRemoveItemFromStores.h: tNetMsg_kRemoveItemFromStores, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cb6c; original file unknown)

#ifndef tNetMsg_kRemoveItemFromStores_h
#define tNetMsg_kRemoveItemFromStores_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f43) returns the map at 0x008408b8. HYPOTHESIS: the fields and the size are
// not known yet; the map's (size, offset) entries decide them, so none is declared and no size
// is checked.
struct tNetMsg_kRemoveItemFromStores: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif	// tNetMsg_kRemoveItemFromStores_h
