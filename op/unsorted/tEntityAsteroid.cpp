// Unit:      unsorted/tEntityAsteroid.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
#include "unsorted/tNetMsg_kKillEntity.h"
#include "Source/entity/entity_physical.h"

#include "unsorted/tEntityAsteroid.h"
// The class is in unsorted/tEntityAsteroid.h; empty lines keep the line numbers.
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"

extern tEntityMgr g_008e1060;
// FUNCTION: STARFLEETOP 0x0041066f
// FUNCTION: STARFLEETOP 0x0041068b
tEntityAsteroid::~tEntityAsteroid() {}
// FUNCTION: STARFLEETOP 0x00410696
void tEntityAsteroid::vfunction4(tObject_00413ac3_arg *aObject)
{
	tPhysicalEntity::vfunction4(aObject);
}

// HYPOTHESIS: sends kKillEntity once while alive; afterwards builds a one-time marker object.
// FUNCTION: STARFLEETOP 0x004109cf
void tEntityAsteroid::vfunction5()
{
	if (!fIsAlive)
	{
		static tObject_0040ce21 marker("He's Dead Jim2");
	}
	else
	{
		fIsAlive = 0;
		if (g_008e1060.fn_004235fa(fID))
		{
			tNetMsg_kKillEntity msg;
			msg.field_0x4 = true;
			gNetControl.mQueueMsg(&msg, tNetMsg::kKillEntity, fID, 0.0);
		}
	}
}
