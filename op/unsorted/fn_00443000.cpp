#include "unsorted/tNetMsg_kGetPercentAtMark_Trigger.h"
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
