//	tNetMsg_kAddItemToStores.h: tNetMsg_kAddItemToStores, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cb7c; original file unknown)

#ifndef tNetMsg_kAddItemToStores_h
#define tNetMsg_kAddItemToStores_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f49) returns the map at 0x008408c8, whose entries are (size, offset):
// 4@4, 4@8, 4@12. What each field means is not known; the types follow the sizes.
struct tNetMsg_kAddItemToStores: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	// HYPOTHESIS: the symbol table calls 0x00441ff0 the destructor, but it takes three arguments;
	// like tNetMsg_kRemoveItemFromStores::fn_00441f67 it runs locally or sends the message on.
	void fn_00441ff0( int a, int b, int c );
	void fn_004429a1( int a, int b, int c );

	int field_0x4;
	int field_0x8;
	int field_0xc;
};

// The map ends at 0x10; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kAddItemToStores_size_is_0x10[sizeof(tNetMsg_kAddItemToStores) == 0x10 ? 1 : -1];

#endif	// tNetMsg_kAddItemToStores_h
