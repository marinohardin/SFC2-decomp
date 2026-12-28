//	tNetMsg_kSetPlayerReady.h: tNetMsg_kSetPlayerReady, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e670; original file unknown)

#ifndef tNetMsg_kSetPlayerReady_h
#define tNetMsg_kSetPlayerReady_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00459a0c) returns the map at 0x0084305c, whose entries are (size, offset):
// 4@4, 1@8. The senders (0x0045b76b, 0x004730ba, 0x00480152) store a player's ID and a flag.
struct tNetMsg_kSetPlayerReady : public tNetMsg
{
#ifdef SET_PLAYER_READY_PLAIN_CONSTRUCTOR	// MATCH-ONLY: 0x00458b0c stores no field before it reads the message in
	tNetMsg_kSetPlayerReady() {}
#else
	// HYPOTHESIS: the constructor 0x00480152 has expanded.
	tNetMsg_kSetPlayerReady() { fField4 = 1; fField8 = 1; }
#endif
	// HYPOTHESIS: the other two senders store only their own values, so they use another one.
	tNetMsg_kSetPlayerReady( long id, unsigned char ready ) { fField4 = id; fField8 = ready; }
	// HYPOTHESIS: 0x0045b76b stores the vftable before it asks for the player's ID, so the call is
	// in a constructor; only that unit defines it.
	explicit tNetMsg_kSetPlayerReady( unsigned char ready );
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	long fField4;
	unsigned char fField8;
};

// The map ends at 9; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kSetPlayerReady_size_is_0xc[sizeof(tNetMsg_kSetPlayerReady) == 0xc ? 1 : -1];

#endif	// tNetMsg_kSetPlayerReady_h
