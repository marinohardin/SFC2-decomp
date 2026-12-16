//	tNetMsg_kGetItemAmountFromStoresAtMark.h: tNetMsg_kGetItemAmountFromStoresAtMark, a network
//	message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cbac; original file unknown)

#ifndef tNetMsg_kGetItemAmountFromStoresAtMark_h
#define tNetMsg_kGetItemAmountFromStoresAtMark_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f5b) returns the map at 0x008408f8, whose entries are (size, offset):
// 4@4, 4@8, 1@12. What each field means is not known; the types follow the sizes.
struct tNetMsg_kGetItemAmountFromStoresAtMark: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	// HYPOTHESIS: the symbol table calls 0x00442208 the destructor, but it takes arguments;
	// like tNetMsg_kClearPreviousStoresTrigger::fn_004422a5 it runs locally or sends the message on.
	void fn_00442208( int a, int b, float c, int d );
	void fn_00442b3b( int a, int b, int c, int d );

	int field_0x4;
	int field_0x8;
	unsigned char field_0xc;
	// HYPOTHESIS: 0x00442208 stores its fourth argument here; the map does not list it.
	unsigned char field_0xd;
};

// The map ends at 0xd; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kGetItemAmountFromStoresAtMark_size_is_0x10[sizeof(tNetMsg_kGetItemAmountFromStoresAtMark) == 0x10 ? 1 : -1];

#endif	// tNetMsg_kGetItemAmountFromStoresAtMark_h
