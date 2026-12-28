#ifndef TNETMSG_KTRANSPORTBOMB_H
#define TNETMSG_KTRANSPORTBOMB_H

#include "Source/network/NetMsgClass.h"
#include "Tiger/tvectormath.h"

struct tNetMsg_kTransportBomb: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the four members as 0x00418430 hands them to 0x004182dd.
	int field_4;
	int field_8;
	tPoint3 field_c;
	int field_18;
};

#endif
