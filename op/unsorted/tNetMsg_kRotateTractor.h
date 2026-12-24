#ifndef TNETMSG_KROTATETRACTOR_H
#define TNETMSG_KROTATETRACTOR_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kRotateTractor: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the rotation asked for, 0 to 2, as tTractorPanel (0x0049302f) stores it.
	char field_4;
};

#endif
