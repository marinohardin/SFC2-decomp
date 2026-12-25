#ifndef TNETMSG_KDEEPSCAN_H
#define TNETMSG_KDEEPSCAN_H

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the fields are not yet known; the map at 0x004139ca decides them.
struct tNetMsg_kDeepScan: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fID;
};

#endif
