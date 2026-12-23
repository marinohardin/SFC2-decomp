#ifndef TNETMSG_KCORRECTPOS_H
#define TNETMSG_KCORRECTPOS_H

#include "Source/network/NetMsgClass.h"
#include "Tiger/tvectormath.h"

struct tNetMsg_kCorrectPos: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the members as 0x00422edb fills them from the ship: its position, its three
	// angles, then the floats at 0x8b0, slot 64's result, 0x8ac, 0x8a0, 0x8a4, 0x8b8 and 0x8b4.
	tPoint3 field_4;
	short field_10;
	short field_12;
	short field_14;
	float field_18;
	float field_1c;
	float field_20;
	float field_24;
	float field_28;
	float field_2c;
	float field_30;
};

#endif
