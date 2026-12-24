#ifndef TNETMSG_KORBIT_H
#define TNETMSG_KORBIT_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kOrbit: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the ID of the ship's target, which tEntity slot 11 returns.
	int field_4;
};

#endif
