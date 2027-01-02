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
#include "unsorted/fn_0090be9c_type.h"

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x004104ab
tEntityAsteroid::tEntityAsteroid()
{
	field_0x92 = g_0090be9c->fn_004105b4() * 8192.0f;
	field_0x90 = g_0090be9c->fn_004105b4() * 8192.0f;
	field_0x94 = g_0090be9c->fn_004105b4() * 8192.0f;
	fSpinX = g_0090be9c->fn_004105b4() * 8192.0f;
	fSpinY = g_0090be9c->fn_004105b4() * 8192.0f;
	fSpinZ = g_0090be9c->fn_004105b4() * 8192.0f;
	fProperties |= 0xb;
	fClassification |= 0x10;
	field_0x1b4 = field_0x1b8 = 0xc800;
	strcpy((char *)&field_0x11c, "Asteroid");
}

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

// FUNCTION: STARFLEETOP 0x00410711
void tEntityAsteroid::vfunction6(float aValue)
{
	{
		float spin = fSpinY * aValue;
		field_0x90 = (int)(field_0x90 + spin) & 0x1fff;
	}
	{
		float spin = fSpinX * aValue;
		field_0x92 = (int)(field_0x92 + spin) & 0x1fff;
	}
	{
		float spin = fSpinZ * aValue;
		field_0x94 = (int)(field_0x94 + spin) & 0x1fff;
	}
}

tObject_00413a8d_arg *fn_0042f39a(const char *aName);

// HYPOTHESIS: the six models and the physical entity field at +0x17c identify the class.
// FUNCTION: STARFLEETOP 0x004107a4
void tEntityAsteroid::fn_004107a4(int type)
{
	const char *model = 0;
	switch (type)
	{
	case 0:
		field_0x17c = 50.0f;
		model = "assets/models/asteroids/RockS.mod";
		break;
	case 1:
		field_0x17c = 500.0f;
		model = "assets/models/asteroids/RockM.mod";
		break;
	case 2:
		field_0x17c = 5000.0f;
		model = "assets/models/asteroids/RockL.mod";
		break;
	case 3:
		field_0x17c = 10.0f;
		model = "assets/models/asteroids/IceS.mod";
		break;
	case 4:
		field_0x17c = 100.0f;
		model = "assets/models/asteroids/IceM.mod";
		break;
	case 5:
		field_0x17c = 1000.0f;
		model = "assets/models/asteroids/IceL.mod";
		break;
	default:
		{
			static tObject_0040ce21 marker("This is bad....very bad");
		}
	}
	if (model)
		fn_00413a8d(fn_0042f39a(model));
	fRadius *= 0.75f;
	tPoint3 zero(0, 0, 0);
	fn_0041089e(&zero);
}

#include "unsorted/tIndividualShipSystem.h"
#include "Tiger/tcrandsequence.h"

extern tCRandomSequence g_0090be68;

// FUNCTION: STARFLEETOP 0x0041089e
void tEntity::fn_0041089e(tPoint3 *aPos)
{
	fCurrPos = *aPos;
	fLastPos = fCurrPos;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004108c8 _$E3

// FUNCTION: STARFLEETOP 0x004108c9
void tEntityAsteroid::vfunction25(tID aID)
{
	tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24(g_008e1060.mFindID(aID));
	if (entity)
	{
		g_0084b47c->vfunction7(0x4c, fID);
		unsigned seed = ((g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet()) & 0x7fffffff;
		tID id = fID;
		entity->vfunction27(id, g_008e1060.fn_004245e1(entity, this), 100, seed, 0xc);
	}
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

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00410a4c _$E5
