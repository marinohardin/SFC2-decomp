//	tNetMsg_kDamage.h: tNetMsg_kDamage, the network message that deals damage to an entity.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x00795e48; original file unknown)

#ifndef tNetMsg_kDamage_h
#define tNetMsg_kDamage_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap is 0x004109c9 (the map at 0x0083bf88).
// HYPOTHESIS: the fields, from what 0x00413541 stores into them.
struct tNetMsg_kDamage: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	short fDirection;
	unsigned short fAmount;
	int fSeed;
	unsigned char fFlags;
	int fID;
};

// HYPOTHESIS: the size the fields above give; the map has not been read.
typedef char tNetMsg_kDamage_size_is_0x14[sizeof(tNetMsg_kDamage) == 0x14 ? 1 : -1];

#endif	// tNetMsg_kDamage_h
