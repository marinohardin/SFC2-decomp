#ifndef TNETMSG_KSENDVOICE_H
#define TNETMSG_KSENDVOICE_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kSendVoice: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: 0x00419e84 fills the three members: an entity ID, a number from 0x22 to 0x25
	// and a byte it clears.
	int field_4;
	int field_8;
	char field_c;
};

#endif
