//	tNetMsg_kSetItemInStores.h: tNetMsg_kSetItemInStores, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cb8c; original file unknown)

#ifndef tNetMsg_kSetItemInStores_h
#define tNetMsg_kSetItemInStores_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00441f4f) returns the map at 0x008408d8, whose entries are (size, offset):
// 4@4, 4@8, 4@12. What each field means is not known; the types follow the sizes.
struct tNetMsg_kSetItemInStores: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	// HYPOTHESIS: the symbol table calls 0x00442079 the destructor, but it takes three arguments;
	// like tNetMsg_kAddItemToStores::fn_00441ff0 it runs locally or sends the message on.
	void fn_00442079( int a, int b, int c );
	// HYPOTHESIS: three ints; only the third is written by fn_00442a2d.
	struct Data
	{
		long field_0x0;
		long field_0x4;
		long field_0x8;
	};
	void fn_0044282e( long a, long b, Data *data, bool c );
	void fn_004428a8( Data *data, bool b );
	// HYPOTHESIS: the local path of fn_00442079, as fn_004429a1 is of tNetMsg_kAddItemToStores::fn_00441ff0.
	void fn_00442a2d( long a, long b, long c );

	int field_0x4;
	int field_0x8;
	int field_0xc;
};

// The map ends at 0x10; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kSetItemInStores_size_is_0x10[sizeof(tNetMsg_kSetItemInStores) == 0x10 ? 1 : -1];

#endif	// tNetMsg_kSetItemInStores_h
