// Unit:      unsorted/fn_00442C87.cpp
// Functions: 0x00442c87 to 0x00442e9d, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tEntity.h"
#include "unsorted/tShipSystemManager.h"
#include "unsorted/fn_004432c7_Object.h"
#include "unsorted/fn_00443f52_owner.h"
#include "unsorted/tNetMsg_kClearPreviousTrigger.h"
#include "unsorted/tNetMsg_kDamageORHealSystem.h"
#include "unsorted/tNetMsg_kDamageSystem.h"
#include "unsorted/tNetMsg_kGetHealthOfSystem.h"
#include "unsorted/tNetMsg_kGetPercentAtMark_Trigger.h"
#include "unsorted/tNetMsg_kQUERRYREQUEST_HEALTH.h"
#include "unsorted/tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE.h"
#include "unsorted/tNetMsg_kSetPercentage.h"

// FUNCTION: STARFLEETOP 0x00442c87
void fn_004432c7_Object::fn_00442c87()
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	for( std::vector<void*>::iterator it = field_0xc.begin(); it != field_0xc.end(); )
	{
		Data *request = (Data *)*it;
		// HYPOTHESIS: this callee and 0x00443f00 are claimed on message classes, but run on this object.
		int whole = ((tNetMsg_kGetPercentAtMark_Trigger *)this)->fn_0044337b( request->field_0x0 );
		if( whole )
		{
			float percent = (float)(fn_00443333( request->field_0x0, true ) / whole);
			if( request->field_0x8 )
			{
				if( percent <= request->field_0x4 )
				{
					// MATCH-ONLY: the second argument is a float, but 0x00443f00 is claimed with an int.
					(((tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE *)this)->*(void (tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::*)( int, float ))&tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::fn_00443f00)( request->field_0x0, percent );
					delete (Data *)*it;
					it = field_0xc.erase( it );
					continue;
				}
			}
			else
			{
				if( percent >= request->field_0x4 )
				{
					(((tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE *)this)->*(void (tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::*)( int, float ))&tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::fn_00443f00)( request->field_0x0, percent );
					delete (Data *)*it;
					it = field_0xc.erase( it );
					continue;
				}
			}
		}
		++it;
	}
}

// HYPOTHESIS: most handlers are claimed on other classes, but run on this object.
// FUNCTION: STARFLEETOP 0x00442d16
bool tShipSystemManager::fn_00442d16( tObject_0041018e_arg *header, const unsigned char *buffer )
{
	// The type byte is read signed here, as in tTacticalStoresManager's fn_00441dfd.
	switch( (char)header->fType )
	{
	case 0x53:
		{
			tNetMsg_kDamageSystem msg;
			msg.mStreamFrom( buffer );
			fn_004434c3( msg.field_0x4, msg.field_0x8 );
		}
		break;
	case 0x54:
		{
			tNetMsg_kDamageSystem msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kDamageORHealSystem *)this)->fn_004437f8( msg.field_0x4, msg.field_0x8 );
		}
		break;
	case 0x55:
		{
			tNetMsg_kSetPercentage msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kSetPercentage *)this)->fn_0044394c( msg.field_0x4, msg.field_0x8, msg.field_0xc );
		}
		break;
	case 0x56:
		{
			tNetMsg_kSetPercentage msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kSetPercentage *)this)->fn_00443c73( msg.field_0x4, msg.field_0x8, msg.field_0xc );
		}
		break;
	case 0x57:
		{
			tNetMsg_kGetHealthOfSystem msg;
			msg.mStreamFrom( buffer );
			int health = ((fn_004432c7_Object *)this)->fn_00443333( msg.field_0x4, true );
			((tNetMsg_kQUERRYREQUEST_HEALTH *)this)->fn_00443e9e( msg.field_0x4, health, false );
		}
		break;
	case 0x58:
		{
			tNetMsg_kGetHealthOfSystem msg;
			msg.mStreamFrom( buffer );
			int whole = ((tNetMsg_kGetPercentAtMark_Trigger *)this)->fn_0044337b( msg.field_0x4 );
			((tNetMsg_kQUERRYREQUEST_HEALTH *)this)->fn_00443e9e( msg.field_0x4, whole, true );
		}
		break;
	case 0x59:
		{
			tNetMsg_kGetPercentAtMark_Trigger msg;
			msg.mStreamFrom( buffer );
			// MATCH-ONLY: the original reads field_0x8 as a float and pushes the flag byte
			// unconverted; the message's header declares them as an int and a byte.
			((fn_00443f52_owner *)this)->fn_00443f52( msg.field_0x4, *(float *)&msg.field_0x8, *(bool *)&msg.field_0xc );
		}
		break;
	case 0x5b:
		{
			tNetMsg_kClearPreviousTrigger msg;
			msg.mStreamFrom( buffer );
			((tNetMsg_kClearPreviousTrigger *)this)->fn_004431d9( msg.field_0x4 );
		}
		break;
	}
	return false;
}

extern char g_00840a6c[];

// HYPOTHESIS: returns the address of the class's static map (0x00840a6c).
// FUNCTION: STARFLEETOP 0x00442e97
const tNetMsg::tMapItem *tNetMsg_kSetPercentage::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00840a6c;
}

extern char g_00840a7c[];

// HYPOTHESIS: returns the address of the class's static map (0x00840a7c).
// FUNCTION: STARFLEETOP 0x00442e9d
const tNetMsg::tMapItem *tNetMsg_kGetHealthOfSystem::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00840a7c;
}
