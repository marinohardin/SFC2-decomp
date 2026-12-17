#include "unsorted/tNetMsg_kGetPercentAtMark_Trigger.h"
#include "unsorted/tNetMsg_kClearPreviousTrigger.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the symbol table gives 0x00443299 no class; it reads an entity ID at 0x4 as the
// message classes around it do.
class fn_00443299_Object
{
public:
	void fn_00443299( int a );

	char field_0x0[0x4];
	int field_0x4;
};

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

// FUNCTION: STARFLEETOP 0x00443299
void fn_00443299_Object::fn_00443299( int a )
{
	// HYPOTHESIS: the entity found is a ship, as the member at 0xad4 is.
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f( field_0x4 );
	if( ship )
		ship->field_ad4->vfunction144( 0, a, 0, 7, -1 );
}
