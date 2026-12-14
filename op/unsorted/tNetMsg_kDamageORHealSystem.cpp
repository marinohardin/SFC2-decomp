#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystemManager.h"
extern tEntityMgr g_008e1060;

// HYPOTHESIS: two four-byte fields, from the 12 bytes the map at 0x00840ad4 has before the next data; names and types unknown.
struct tNetMsg_kDamageORHealSystem: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	// HYPOTHESIS: field_0x4 is an entity ID; the two arguments are the fields of the message sent on.
	// HYPOTHESIS: the symbol table calls 0x00442eb5 the destructor, but it takes two arguments;
	// it is the message 0x53 twin of fn_00442f28.
	void fn_00442eb5( int a, int b );
	void fn_00442f28( int a, int b );
	void fn_004437f8( int a, int b );
	int field_0x4;
	int field_0x8;
};

// FUNCTION: STARFLEETOP 0x00442eb5
void tNetMsg_kDamageORHealSystem::fn_00442eb5( int a, int b )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		// HYPOTHESIS: `this` is the tShipSystemManager whose m04 is field_0x4 here.
		((tShipSystemManager *)this)->fn_004434c3( a, b );
	else
	{
		tNetMsg_kDamageORHealSystem msg;
		msg.field_0x8 = b;
		msg.field_0x4 = a;
		gNetControl.mQueueMsg( &msg, 0x53, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x00442f22
const tNetMsg::tMapItem *tNetMsg_kDamageORHealSystem::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kDamageORHealSystem, field_0x4),
		MAKE_NMMI(tNetMsg_kDamageORHealSystem, field_0x8),
		{	0, 0	}	// Terminator
	};
	return(map);
}

// FUNCTION: STARFLEETOP 0x00442f28
void tNetMsg_kDamageORHealSystem::fn_00442f28( int a, int b )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_004437f8( a, b );
	else
	{
		tNetMsg_kDamageORHealSystem msg;
		msg.field_0x8 = b;
		msg.field_0x4 = a;
		gNetControl.mQueueMsg( &msg, 0x54, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}
