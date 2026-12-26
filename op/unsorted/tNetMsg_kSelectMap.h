//	tNetMsg_kSelectMap.h: tNetMsg_kSelectMap, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e6d0; original file unknown)

#ifndef tNetMsg_kSelectMap_h
#define tNetMsg_kSelectMap_h 1

#include "Tiger/tstring.h"
#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the constructor is 0x0045a37b, next to mGetMap (0x0045a3bb). The two strings are
// the ones 0x0045bed7 destroys in the message on its stack; it uses the first as a name. What
// the 12 bytes before them hold is not known.
struct tNetMsg_kSelectMap: public tNetMsg
{
	tNetMsg_kSelectMap();
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	short field_4;	// 0x0045a837 stores a word here, its last argument less one
	short field_6;
	int field_8;
	int field_C;
	tString field_10;
	tString field_38;
};

#endif	// tNetMsg_kSelectMap_h
