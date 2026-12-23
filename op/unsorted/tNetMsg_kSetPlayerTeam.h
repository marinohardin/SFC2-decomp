//	tNetMsg_kSetPlayerTeam.h: tNetMsg_kSetPlayerTeam, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e680; original file unknown)

#ifndef tNetMsg_kSetPlayerTeam_h
#define tNetMsg_kSetPlayerTeam_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00459a12) returns the map at 0x00843068, whose entries are (size, offset):
// 4@4, 4@8. What each field means is not known; the types follow the sizes.
struct tNetMsg_kSetPlayerTeam: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	int field_0x4;
	int field_0x8;
};

// The map ends at 0xc; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kSetPlayerTeam_size_is_0xc[sizeof(tNetMsg_kSetPlayerTeam) == 0xc ? 1 : -1];

#endif	// tNetMsg_kSetPlayerTeam_h
