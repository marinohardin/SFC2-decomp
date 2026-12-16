#include "unsorted/tNetMsg_kGetPercentAtMark_Trigger.h"
#include "unsorted/tNetMsg_kClearPreviousTrigger.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00443169
void tNetMsg_kGetPercentAtMark_Trigger::fn_00443169( int a, int b, unsigned char c )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_0044337b( a );
	else
	{
		tNetMsg_kGetPercentAtMark_Trigger msg;
		msg.field_0x4 = a;
		msg.field_0x8 = b;
		msg.field_0xc = c;
		gNetControl.mQueueMsg( &msg, 0x59, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x004431d9
void tNetMsg_kClearPreviousTrigger::fn_004431d9( int a )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_0044323c( a );
	else
	{
		tNetMsg_kClearPreviousTrigger msg;
		msg.field_0x4 = a;
		gNetControl.mQueueMsg( &msg, 0x5b, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}
