// Unit:      unsorted/tNetMsg_kSetPercentage.cpp
// Functions: 0x00442f95 to 0x0044300f, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: an int at 0x4, a float at 0x8 and a byte at 0xc, from the stores of the two
// functions below; names unknown.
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

// FUNCTION: STARFLEETOP 0x00442f95
void tNetMsg_kSetPercentage::fn_00442f95( int a, float b, unsigned char c )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_0044394c( a, b, c );
	else
	{
		tNetMsg_kSetPercentage msg;
		msg.field_0x8 = b;
		msg.field_0x4 = a;
		msg.field_0xc = c;
		gNetControl.mQueueMsg( &msg, 0x55, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x0044300f
void tNetMsg_kSetPercentage::fn_0044300f( int a, float b, unsigned char c )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_00443c73( a, b, c );
	else
	{
		tNetMsg_kSetPercentage msg;
		msg.field_0x8 = b;
		msg.field_0x4 = a;
		msg.field_0xc = c;
		gNetControl.mQueueMsg( &msg, 0x56, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}
