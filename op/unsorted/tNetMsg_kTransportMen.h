#ifndef TNETMSG_KTRANSPORTMEN_H
#define TNETMSG_KTRANSPORTMEN_H

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the message 0x00456aa5 and 0x00456c50 build on the stack (vftable 0x00797104); the
// meaning of the members is not known beyond what those two store.
struct tNetMsg_kTransportMen: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	int field_4;	// 0x00456c50 stores 3; 0x00456aa5 leaves it unset
	int field_8;	// an id
	int field_c;	// what slot 36 of the transporters returns; also the destination
	int field_10;	// the transporters' field_c0
	int field_14;	// HYPOTHESIS: only the size says so; neither function stores it
};

#endif
