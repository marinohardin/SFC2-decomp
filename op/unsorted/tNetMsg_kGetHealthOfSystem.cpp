// Unit:      unsorted/tNetMsg_kGetHealthOfSystem.cpp
// Functions: 0x00443089 to 0x004430f9, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetMsg_kGetPercentAtMark_Trigger.h"
#include "unsorted/tNetMsg_kQUERRYREQUEST_HEALTH.h"

extern tEntityMgr g_008e1060;

#include "unsorted/tNetMsg_kGetHealthOfSystem.h"












// FUNCTION: STARFLEETOP 0x00443089
void tNetMsg_kGetHealthOfSystem::fn_00443089( int a )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
	{
		// HYPOTHESIS: the two local halves are other message classes' members, run on this object.
		int r = ((tNetMsg_kGetPercentAtMark_Trigger *)this)->fn_0044337b( a );
		((tNetMsg_kQUERRYREQUEST_HEALTH *)this)->fn_00443e9e( a, r, false );
	}
	else
	{
		tNetMsg_kGetHealthOfSystem msg;
		msg.field_0x4 = a;
		gNetControl.mQueueMsg( &msg, 0x57, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x004430f9
void tNetMsg_kGetHealthOfSystem::fn_004430f9( int a )
{
	if( g_008e1060.fn_004235fa( field_0x4 ) )
	{
		int r = ((tNetMsg_kGetPercentAtMark_Trigger *)this)->fn_0044337b( a );
		((tNetMsg_kQUERRYREQUEST_HEALTH *)this)->fn_00443e9e( a, r, true );
	}
	else
	{
		tNetMsg_kGetHealthOfSystem msg;
		msg.field_0x4 = a;
		gNetControl.mQueueMsg( &msg, 0x58, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}
