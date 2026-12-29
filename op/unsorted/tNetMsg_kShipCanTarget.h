#ifndef TNETMSG_KSHIPCANTARGET_H
#define TNETMSG_KSHIPCANTARGET_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kShipCanTarget: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: a flag; 0x00418430 sets or clears a bit of the entity's properties by it.
	char field_4;
};

#endif
