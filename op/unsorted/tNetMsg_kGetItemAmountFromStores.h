//	tNetMsg_kGetItemAmountFromStores.h: tNetMsg_kGetItemAmountFromStores, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cb9c; original file unknown)

#ifndef tNetMsg_kGetItemAmountFromStores_h
#define tNetMsg_kGetItemAmountFromStores_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f55) returns the map at 0x008408e8, whose entries are (size, offset):
// 4@4, 4@8, 4@12. What each field means is not known; the types follow the sizes.
struct tNetMsg_kGetItemAmountFromStores: public tNetMsg
{
	// HYPOTHESIS: the symbol table calls 0x00442102 and 0x00442185 the destructor, but each takes
	// three arguments; like tNetMsg_kGetItemAmountFromStoresAtMark::fn_00442208 they run locally
	// (0x00442a5f, 0x00442a96) or send the message on (commands 0x62 and 0x63). The message
	// carries the first two; the third goes to the local call only. Neither sets field_0xc.
	void fn_00442102( int a, int b, int c );
	void fn_00442185( int a, int b, int c );
	void fn_00442a5f( int a, int b, int c );
	void fn_00442a96( int a, int b, int c );

	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	int field_0x4;
	int field_0x8;
	int field_0xc;
};

// The map ends at 0x10; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kGetItemAmountFromStores_size_is_0x10[sizeof(tNetMsg_kGetItemAmountFromStores) == 0x10 ? 1 : -1];

#endif	// tNetMsg_kGetItemAmountFromStores_h
