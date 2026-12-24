//	tNetMsg_kEnableShipModeChange.h: the ship mode message the helm officer queues.

#ifndef TNETMSG_KENABLESHIPMODECHANGE_H
#define TNETMSG_KENABLESHIPMODECHANGE_H

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the member names; the message's class is named by the vtable it stores.
struct tNetMsg_kEnableShipModeChange : public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	int field_4;	// the mode
	bool field_8;	// on or off
};

#endif
