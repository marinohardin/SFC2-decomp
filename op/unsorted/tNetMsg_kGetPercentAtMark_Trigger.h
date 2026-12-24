//	tNetMsg_kGetPercentAtMark_Trigger.h: tNetMsg_kGetPercentAtMark_Trigger, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cbfc; original file unknown)

#ifndef tNetMsg_kGetPercentAtMark_Trigger_h
#define tNetMsg_kGetPercentAtMark_Trigger_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00442ea3) returns the map at 0x00840a84, whose entries are (size, offset):
// 4@4, 4@8, 1@12. What each field means is not known; the types follow the sizes.
struct tNetMsg_kGetPercentAtMark_Trigger: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	// HYPOTHESIS: the symbol table calls 0x00443169 the destructor, but it takes arguments;
	// like tNetMsg_kClearPreviousStoresTrigger::fn_004422a5 it runs locally or sends the message on.
	void fn_00443169( int a, int b, unsigned char c );
	// HYPOTHESIS: the local half takes only the first argument (one push before the call).
	// It returns a value: 0x00443089 and 0x004430f9 pass its eax on.
	int fn_0044337b( int a );

	int field_0x4;
	int field_0x8;
	unsigned char field_0xc;
};

// The map ends at 0xd; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kGetPercentAtMark_Trigger_size_is_0x10[sizeof(tNetMsg_kGetPercentAtMark_Trigger) == 0x10 ? 1 : -1];

#endif	// tNetMsg_kGetPercentAtMark_Trigger_h
