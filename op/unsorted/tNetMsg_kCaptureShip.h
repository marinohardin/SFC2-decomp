#ifndef TNETMSG_KCAPTURESHIP_H
#define TNETMSG_KCAPTURESHIP_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kCaptureShip: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the field name; 0x00437d56 stores one int before queuing.
	int field_4;
};

#endif
