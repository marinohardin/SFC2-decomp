//	tShipSpeedBar.cpp: members of tShipSpeedBar.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tShipSpeedBar.h"
#include "unsorted/tNetMsg_kAdjustSpeed.h"	// before tEntity.h: tNetMsg is a struct
#include "unsorted/tAIHelmOfficer.h"	// tObject_00525081
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004c019f
void tShipSpeedBar::vfunction55( float value )
{
	float old = field_114;
	vfunction51( value );
	if ( field_114 != old && field_0x4 != 0 )
	{
		if ( gNetControl.fn_004317bd() )
		{
			tNetMsg_kAdjustSpeed msg;
			// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
			int playerID = ( (tObject_00525081 *)&g_008e1060 )->fn_00525081();
			if ( playerID > 0 )
			{
				msg.field_0x4 = field_114;
				gNetControl.mQueueMsg( &msg, tNetMsg::kAdjustSpeedAbs, playerID, 250.0 );
			}
		}
	}
}
