#ifndef TNETMSG_KMOVETO_H
#define TNETMSG_KMOVETO_H

#include "Source/network/NetMsgClass.h"
#include "Tiger/tvectormath.h"

// HYPOTHESIS: the order to move to a point, which 0x004ce947 builds on the stack.
struct tNetMsg_kMoveTo: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	tPoint3 field_4;
};

#endif
