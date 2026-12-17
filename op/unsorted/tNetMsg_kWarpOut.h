#ifndef TNETMSG_KWARPOUT_H
#define TNETMSG_KWARPOUT_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kWarpOut: public tNetMsg
{
	// HYPOTHESIS: an inline constructor that clears field_4; 0x00422cd3 stores it beside the
	// vtable.
	tNetMsg_kWarpOut() { field_4 = 0.0f; }

	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: a float; 0x00422cd3 stores 0.0f into it with fldz/fstp before queuing.
	float field_4;
};

#endif
