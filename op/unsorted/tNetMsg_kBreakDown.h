#ifndef TNETMSG_KBREAKDOWN_H
#define TNETMSG_KBREAKDOWN_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kBreakDown: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the names; 0x0043c653 stores a word of the owner and its argument.
	short field_4;
	char field_6;
};

#endif
