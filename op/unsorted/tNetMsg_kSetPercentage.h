//	tNetMsg_kSetPercentage.h: tNetMsg_kSetPercentage, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079cc1c; original file unknown)

#ifndef tNetMsg_kSetPercentage_h
#define tNetMsg_kSetPercentage_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: an int at 0x4, a float at 0x8 and a byte at 0xc, from the stores of 0x00442f95
// and 0x0044300f; names unknown.
struct tNetMsg_kSetPercentage: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the symbol table calls 0x00442f95 and 0x0044300f destructors, but they take
	// three arguments; each runs locally or sends the message on.
	void fn_00442f95( int a, float b, unsigned char c );
	void fn_0044300f( int a, float b, unsigned char c );
	// The local halves of the two.
	void fn_0044394c( int a, float b, unsigned char c );
	void fn_00443c73( int a, float b, unsigned char c );

	int field_0x4;
	float field_0x8;
	unsigned char field_0xc;
};

#endif	// tNetMsg_kSetPercentage_h
