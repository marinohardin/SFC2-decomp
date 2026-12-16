#include "unsorted/tNetMsg_kClearPreviousStoresTrigger.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004422a5
void tNetMsg_kClearPreviousStoresTrigger::fn_004422a5( int a, int b )
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_004423ac( a, b );
	else
	{
		tNetMsg_kClearPreviousStoresTrigger msg;
		msg.field_0x4 = a;
		msg.field_0x8 = b;
		gNetControl.mQueueMsg( &msg, 0x66, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}
