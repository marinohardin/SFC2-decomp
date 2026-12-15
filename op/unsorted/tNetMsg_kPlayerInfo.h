#ifndef TNETMSG_KPLAYERINFO_H
#define TNETMSG_KPLAYERINFO_H

#include "Source/network/NetMsgClass.h"

// RTTI names the class (parent tNetMsg, vtable 0x007986ac); slot 0 (0x00433857) returns its
// map (0x0083ef58), slots 1 and 2 are tNetMsg's. 0x004733f4 sends one. Its fields are not
// recovered, so no size is checked.
struct tNetMsg_kPlayerInfo: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif
