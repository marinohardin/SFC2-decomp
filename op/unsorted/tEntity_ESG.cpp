#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntity_Weapons.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tNetMsg_kKillEntity.h"
#include "unsorted/tFx_Base.h"

extern tEntityMgr g_008e1060;
extern double g_0090bef0;

// HYPOTHESIS: both return a float; the first takes the byte flag of the target, which the
// original widens with a zero extension.
float fn_004dda6f(int aValue);
float fn_004dda7b();

// HYPOTHESIS: the stream archive helpers; see Source/entity/entity_physical.cpp.
void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041dbc5
tEntity_ESG::tEntity_ESG()
{
	fClassification |= 0x40;
	fProperties |= 5;
	field_0x254 = 0;
	field_0x258 = 0;
}

// FUNCTION: STARFLEETOP 0x0041dbed
void tEntity_ESG::vfunction26(short a1, int a2, int a3, int a4, int a5)
{
}

// FUNCTION: STARFLEETOP 0x0041dbf0
int tEntity_ESG::vfunction18()
{
	return 0xb;
}

// HYPOTHESIS: the ints at +0x1f0 and +0x1f4 are effects (tFx_Base); slot 10 ends them.
// FUNCTION: STARFLEETOP 0x0041dbf4
// FUNCTION: STARFLEETOP 0x0041dc10
tEntity_ESG::~tEntity_ESG()
{
	tFx_Base *&lance = *(tFx_Base **)&field_0x1f0;
	if (lance)
	{
		lance->vfunction10();
		lance = 0;
	}
	tFx_Base *&other = *(tFx_Base **)&field_0x1f4;
	if (other)
	{
		other->vfunction10();
		other = 0;
	}
	vfunction72();
}

// FUNCTION: STARFLEETOP 0x0041dc7c
void tEntity_ESG::vfunction5()
{
	if (fIsAlive)
	{
		vfunction72();
		fIsAlive = 0;
		if (g_008e1060.fn_004235fa(fID))
		{
			tNetMsg_kKillEntity msg;
			msg.field_0x4 = true;
			gNetControl.mQueueMsg(&msg, tNetMsg::kKillEntity, fID, 0.0);
		}
	}
}

// FUNCTION: STARFLEETOP 0x0041dccf
char tEntity_ESG::vfunction70(int a1, int a2, int a3, char a4, int *a5, char a6, float a7)
{
	char result = tEntity_Weapon::vfunction67(a1, a2, a3, 0x1e, a4, a5, a6, 0.0f);
	tObject_00423831_entity *entity = g_008e1060.fn_0042496f(field_0x1c4);
	if (field_0x1f0)
		((tFx_Base *)field_0x1f0)->vfunction15(tPoint3(0.25f, 0.25f, 0.25f));
	field_0x25c = 1.0f - fn_004dda7b() / (fn_004dda7b() + fn_004dda6f((unsigned char)((vfunction33_result *)entity)->fn_0041021f()));
	g_0084b47c->vfunction7(0x1e, field_0x1c4);
	return result;
}

// FUNCTION: STARFLEETOP 0x0041dd82
void tEntity_ESG::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity_Weapon::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity ESG:", s, mode);
	fn_0040e689(s);
	fn_0040e691(s);
}

// The mode byte at +0x1c0 selects a kind 0 to 3 for the call at offset 0x38 of the object at
// 0x0084b47c, whose result goes to +0x254.
// FUNCTION: STARFLEETOP 0x0041ddbd
void tEntity_ESG::vfunction71()
{
	if (field_0x1c0 == 1)
		field_0x254 = g_0084b47c->vfunction15(0, field_0x1c4);
	else if (field_0x1c0 == 2)
		field_0x254 = g_0084b47c->vfunction15(1, field_0x1c4);
	else if (field_0x1c0 == 4)
		field_0x254 = g_0084b47c->vfunction15(2, field_0x1c4);
	else if (field_0x1c0 == 0)
		field_0x254 = g_0084b47c->vfunction15(3, field_0x1c4);
}

// FUNCTION: STARFLEETOP 0x0041de27
void tEntity_ESG::vfunction72()
{
	if (field_0x254)
	{
		if (field_0x1c0 == 1)
			g_0084b47c->vfunction16(field_0x254, 0, field_0x1c4);
		else if (field_0x1c0 == 2)
			g_0084b47c->vfunction16(field_0x254, 1, field_0x1c4);
		else if (field_0x1c0 == 4)
			g_0084b47c->vfunction16(field_0x254, 2, field_0x1c4);
		else if (field_0x1c0 == 0)
			g_0084b47c->vfunction16(field_0x254, 3, field_0x1c4);
		field_0x254 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0041dea0
void tEntity_ESG::vfunction3()
{
	double elapsed = g_0090bef0;
	elapsed -= field_0x1e0;
	// HYPOTHESIS: the entity the lookup returns is a ship; the flag and the matrix are read
	// from it as in tEntityShip.cpp and tAICaptain.cpp.
	tObject_00423831_entity *entity = g_008e1060.fn_0042496f(field_0x1c4);
	if (entity)
	{
		field_0x248 = elapsed / (fn_004dda7b() + fn_004dda6f((unsigned char)((vfunction33_result *)entity)->fn_0041021f()));
		if (!field_0x258 && field_0x248 > field_0x25c)
		{
			field_0x258 = 1;
			vfunction71();
		}
	}
	// HYPOTHESIS: the int at +0x1f0 is the lance's effect, a tFx_Base. The original has no
	// second test of the entity; this form is the one VC6 folds both tests into.
	if (!entity)
		vfunction5();
	else if (field_0x1f0)
	{
		tPoint3 point;
		((tPhysicalEntity *)entity)->fn_00413b34(true)->mTransform(point, *(tPoint3 *)&field_0x1c8[0x4]);
		((tFx_Base *)field_0x1f0)->vfunction12(point, point, field_0x248);
		((tFx_Base *)field_0x1f0)->vfunction13();
	}
}

// FUNCTION: STARFLEETOP 0x0041df7a
void tEntity_ESG::vfunction22(unsigned aIndex, void *aRecord)
{
	if (aIndex < vfunction21())
	{
		int32 *record = (int32 *)aRecord;
		record[0] = 5;
		// HYPOTHESIS: as in tEntity_PPDFire.cpp, the lookup returns tPhysicalEntity and slot 29
		// transforms a point by the entity's matrix.
		tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_0042496f(field_0x1c4);
		if (entity != 0)
			*(tPoint3 *)&record[4] = entity->vfunction30(tPoint3(0.0f, 0.0f, 0.0f));
		double elapsed = g_0090bef0 - field_0x1e0;
		float value;
		if (elapsed >= 0.0)
		{
			double duration = field_0x1e8;
			elapsed /= duration;
			value = (1.0f - (float)elapsed) * 100.0f;
			if (value <= 0.0f)
				value = 0.0f;
		}
		else
			value = 0.0f;
		((float *)record)[10] = value;
		// MATCH-ONLY: tEntity_Weapon.h does not yet declare the point at +0x220.
		*(tPoint3 *)&record[7] = *(tPoint3 *)&field_0x1f8[0x28];
	}
}

// FUNCTION: STARFLEETOP 0x0042167b
int tEntity_ESG::vfunction21()
{
	return 1;
}
