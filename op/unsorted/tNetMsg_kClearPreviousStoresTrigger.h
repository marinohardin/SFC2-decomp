//	tNetMsg_kClearPreviousStoresTrigger.h: tNetMsg_kClearPreviousStoresTrigger, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cbbc; original file unknown)

#ifndef tNetMsg_kClearPreviousStoresTrigger_h
#define tNetMsg_kClearPreviousStoresTrigger_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f61) returns the map at 0x00840908, whose entries are (size, offset):
// 4@4, 4@8. What each field means is not known; the types follow the sizes.
struct tNetMsg_kClearPreviousStoresTrigger: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	// HYPOTHESIS: the symbol table calls 0x004422a5 the destructor, but it takes two arguments;
	// like tNetMsg_kDamageORHealSystem::fn_00442eb5 it runs locally or sends the message on.
	void fn_004422a5( int a, int b );
	void fn_004423ac( int a, int b );

	int field_0x4;
	int field_0x8;
};

// The map ends at 0xc; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kClearPreviousStoresTrigger_size_is_0xc[sizeof(tNetMsg_kClearPreviousStoresTrigger) == 0xc ? 1 : -1];

#endif	// tNetMsg_kClearPreviousStoresTrigger_h
