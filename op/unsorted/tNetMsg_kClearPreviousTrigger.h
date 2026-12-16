//	tNetMsg_kClearPreviousTrigger.h: tNetMsg_kClearPreviousTrigger, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cbec; original file unknown)

#ifndef tNetMsg_kClearPreviousTrigger_h
#define tNetMsg_kClearPreviousTrigger_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00442ea9) returns the map at 0x00840a94, whose entries are (size, offset):
// 4@4. What each field means is not known; the types follow the sizes.
struct tNetMsg_kClearPreviousTrigger: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	// HYPOTHESIS: the symbol table calls 0x004431d9 the destructor, but it takes an argument;
	// like tNetMsg_kGetPercentAtMark_Trigger::fn_00443169 it runs locally or sends the message on.
	void fn_004431d9( int a );
	// HYPOTHESIS: the local half takes the same argument.
	void fn_0044323c( int a );

	int field_0x4;
};

// The map ends at 0x8; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kClearPreviousTrigger_size_is_0x8[sizeof(tNetMsg_kClearPreviousTrigger) == 0x8 ? 1 : -1];

#endif	// tNetMsg_kClearPreviousTrigger_h
