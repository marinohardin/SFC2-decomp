//	tNetMsg_kDamageSystem.h: tNetMsg_kDamageSystem, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cc2c; original file unknown)

#ifndef tNetMsg_kDamageSystem_h
#define tNetMsg_kDamageSystem_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: two four-byte fields, as the map at 0x00840a9c has room for; names and types unknown.
struct tNetMsg_kDamageSystem: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
};

#endif	// tNetMsg_kDamageSystem_h
