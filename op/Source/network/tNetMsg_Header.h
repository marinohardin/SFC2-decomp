#ifndef TNETMSG_HEADER_H
#define TNETMSG_HEADER_H

#include "Source/network/NetMsgClass.h"

// The header streamed in front of every queued message (RTTI .?AUtNetMsg_Header@@, vtable
// 0x0079867c). HYPOTHESIS: field names; types are from mQueueMsg's stores.
struct tNetMsg_Header: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	double field_8;
	unsigned char field_10;
	int field_14;
};

// 0x18: the vtable pointer, the double at +0x8 (8-aligned), the byte at +0x10 and the int at +0x14.
typedef char tNetMsg_Header_size_is_0x18[sizeof(tNetMsg_Header) == 0x18 ? 1 : -1];

#endif
