#ifndef TNETMSG_KSETPLAYERBPVLIMIT_H
#define TNETMSG_KSETPLAYERBPVLIMIT_H

#include "Source/network/NetMsgClass.h"

// RTTI names the class (parent tNetMsg, vtable 0x0079e650); slot 0 (0x00459a24) returns its
// map (0x00843098), slots 1 and 2 are tNetMsg's. 0x00473243 builds one on the stack (its
// vtable and two words) and sends it. Its fields are not recovered, so no size is checked.
struct tNetMsg_kSetPlayerBPVLimit: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	// HYPOTHESIS: the player and the limit, from 0x00473243's stores.
	int field_0x4;
	int field_0x8;
};

#endif
