#ifndef TNETMSG_KCREATEESG_H
#define TNETMSG_KCREATEESG_H

#include "Source/network/NetMsgClass.h"

struct tNetMsg_kCreateESG: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// The fields are read from the function that sends the message, 0x004dcdde.
	int field_04;
	int field_08;
	unsigned char field_0c;
	unsigned char field_0d;
	int field_10;
	unsigned char field_14;
	float field_18;
};

typedef char tNetMsg_kCreateESG_size_check[ sizeof( tNetMsg_kCreateESG ) == 0x1c ? 1 : -1 ];

#endif
