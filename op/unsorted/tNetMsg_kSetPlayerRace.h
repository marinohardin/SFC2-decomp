//	tNetMsg_kSetPlayerRace.h: tNetMsg_kSetPlayerRace, a network message.
// Evidence:  class (RTTI: base tNetMsg; original file unknown)

#ifndef tNetMsg_kSetPlayerRace_h
#define tNetMsg_kSetPlayerRace_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: five 4-byte fields, from the map at 0x00843080; their types and names are not known.
struct tNetMsg_kSetPlayerRace: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
	int field_0xc;
	int field_0x10;
	int field_0x14;
};

#endif	// tNetMsg_kSetPlayerRace_h
