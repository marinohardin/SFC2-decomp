#ifndef TNETMSG_KUPDATECLOAKSTATUS_H
#define TNETMSG_KUPDATECLOAKSTATUS_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kUpdateCloakStatus: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: what tCloakSystem's slot 101 returns (0x00449c58 stores it here and sends it).
	int field_0x4;
};

#endif
