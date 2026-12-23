#include "unsorted/tNetMsg_kGetItemAmountFromStores.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00442102
void tNetMsg_kGetItemAmountFromStores::fn_00442102( int a, int b, int c )
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_00442a5f( a, b, c );
	else
	{
		tNetMsg_kGetItemAmountFromStores msg;
		msg.field_0x4 = a;
		msg.field_0x8 = b;
		gNetControl.mQueueMsg( &msg, 0x62, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x00442185
void tNetMsg_kGetItemAmountFromStores::fn_00442185( int a, int b, int c )
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_00442a96( a, b, c );
	else
	{
		tNetMsg_kGetItemAmountFromStores msg;
		msg.field_0x4 = a;
		msg.field_0x8 = b;
		gNetControl.mQueueMsg( &msg, 0x63, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}
