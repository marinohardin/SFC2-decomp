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

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ea51(short *, tSFCStream &s, unsigned char mode, char *);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x004106a2
void tEntityAsteroid::vfunction11(tSFCStream &s, int32u mode)
{
	fn_0040ed22(s, mode);
	fn_0040ecfd("EntityAsteroid:", s, mode);
	fn_0040e689(s);
	fn_0040ea51(&fSpinX, s, mode, "fSpinX");
	fn_0040ea51(&fSpinY, s, mode, "fSpinY");
	fn_0040ea51(&fSpinZ, s, mode, "fSpinZ");
	fn_0040e691(s);
}

#include "Source/entity/tNetMsg_kDamage.h"

// FUNCTION: STARFLEETOP 0x0041095a
void tEntityAsteroid::vfunction7(tObject_0041018e_arg *param_1, int param_2)
{
	switch (param_1->fType)
	{
	case tNetMsg::kDamage:
		{
			tNetMsg_kDamage msg;
			msg.mStreamFrom((const unsigned char *)param_2);
			vfunction26(msg.fDirection, msg.fAmount, msg.fSeed, msg.fFlags, msg.fID);
		}
		break;
	case 0x15:
		if (!g_008e1060.fn_004235fa(fID))
			vfunction5();
		break;
	default:
		tPhysicalEntity::vfunction7(param_1, param_2);
	}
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
