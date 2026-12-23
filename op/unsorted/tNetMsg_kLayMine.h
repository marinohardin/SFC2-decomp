#ifndef TNETMSG_KLAYMINE_H
#define TNETMSG_KLAYMINE_H

#include "Source/network/NetMsgClass.h"
#include "Tiger/tvectormath.h"

struct tNetMsg_kLayMine: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: 0x0043d1da fills the four members: where the mine goes, the ID it will have,
	// 2 or 0 by the kind of mine, and a byte it clears.
	tPoint3 field_4;
	int field_10;
	unsigned char field_14;
	char field_15;
};

#endif
