#ifndef TNETMSG_KSELECTTARGET_H
#define TNETMSG_KSELECTTARGET_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kSelectTarget: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the ID of the new target, which 0x00418430 hands to 0x004168ff.
	int field_4;
};

#endif
