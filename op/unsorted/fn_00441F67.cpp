#include "unsorted/tNetMsg_kRemoveItemFromStores.h"
#include "unsorted/tNetMsg_kAddItemToStores.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00441f67
void tNetMsg_kRemoveItemFromStores::fn_00441f67( int a, int b, int c )
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_00442913( a, b, c );
	else
	{
		tNetMsg_kRemoveItemFromStores msg;
		msg.field_0x4 = a;
		msg.field_0xc = c;
		msg.field_0x8 = b;
		gNetControl.mQueueMsg( &msg, 0x5f, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x00441ff0
void tNetMsg_kAddItemToStores::fn_00441ff0( int a, int b, int c )
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_004429a1( a, b, c );
	else
	{
		tNetMsg_kAddItemToStores msg;
		msg.field_0x4 = a;
		msg.field_0x8 = b;
		msg.field_0xc = c;
		gNetControl.mQueueMsg( &msg, 0x60, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}
