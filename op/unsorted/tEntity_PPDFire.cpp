//	tEntity_PPDFire.cpp: tEntity_PPDFire, a weapon entity.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tEntity_Weapons.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tFx_PPDPulse.h"
#include <math.h>
#include "unsorted/tIndividualShipSystem.h"
#include "Tiger/tcrandsequence.h"

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041d3a1
tEntity_PPDFire::tEntity_PPDFire()
{
	fClassification |= 0x40;
	fProperties |= 5;
	((tPoint3 *)&field_0x1f8[0x0])->mSet(0.0f, 0.0f, 0.0f);
	field_0x248 = false;
	field_0x24c.mIdentity();
	// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6.
	field_0x290 = -2 - (int)((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(-5);
	field_0x294 = -2 - (int)((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(-5);
	field_0x29c = 0;
	field_0x2a0 = 0;
	field_0x2a4 = 0;
	field_0x2a8 = 0;
	field_0x2ac = 0;
	field_0x2b0 = 0;
	field_0x2b4 = 0;
}

// FUNCTION: STARFLEETOP 0x0041d4bb
int tEntity_PPDFire::vfunction18()
{
	return 10;
}

// HYPOTHESIS: the ints at +0x1f0, +0x29c and +0x1f4 are the shot's effects (tFx_Base); slot 10
// ends them. Those from +0x2a0 on are handles, which slot 7 of the object at 0x0084b47c takes.
// FUNCTION: STARFLEETOP 0x0041d4bf
// FUNCTION: STARFLEETOP 0x0041d4db
tEntity_PPDFire::~tEntity_PPDFire()
{
	tFx_Base *&beam = *(tFx_Base **)&field_0x1f0;
	if (beam)
	{
		beam->vfunction10();
		beam = 0;
	}
	tFx_Base *&second = *(tFx_Base **)&field_0x29c;
	if (second)
	{
		second->vfunction10();
		second = 0;
	}
	tFx_Base *&flash = *(tFx_Base **)&field_0x1f4;
	if (flash)
	{
		flash->vfunction10();
		flash = 0;
	}
	g_0084b47c->vfunction8(field_0x2a0);
	g_0084b47c->vfunction8(field_0x2a4);
	g_0084b47c->vfunction8(field_0x2a8);
	g_0084b47c->vfunction8(field_0x2ac);
	g_0084b47c->vfunction8(field_0x2b0);
	g_0084b47c->vfunction8(field_0x2b4);
}

// FUNCTION: STARFLEETOP 0x0041d5be
void tEntity_PPDFire::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity_Weapon::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity PPD Fire:", s, mode);
	fn_0040e689(s);
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x0041d5f9
int tEntity_PPDFire::vfunction21()
{
	return 2;
}

extern double g_0090bef0;
extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0041d5fd
void tEntity_PPDFire::vfunction22(unsigned aIndex, void *aRecord)
{
	if (aIndex < vfunction21())
	{
		int32 *record = (int32 *)aRecord;
		record[0] = 5;
		tPhysicalEntity *entity;
		// HYPOTHESIS: the entity manager's lookup returns tPhysicalEntity; slot 29 transforms
		// a point by the entity's matrix.
		if (aIndex == 0)
			entity = (tPhysicalEntity *)g_008e1060.fn_0042496f(field_0x1c4);
		else
			entity = (tPhysicalEntity *)g_008e1060.fn_0042496f(fTargetID);
		if (entity != 0)
			*(tPoint3 *)&record[4] = entity->vfunction30(tPoint3(0.0f, 0.0f, 0.0f));
		// MATCH-ONLY: the duration local gives the original's separate load before the divide.
		double duration = field_0x1e8;
		float value = (1.0f - (float)((g_0090bef0 - field_0x1e0) / duration)) * 5.0f;
		if (value <= 0.0f)
			value = 0.0f;
		((float *)record)[10] = value;
		// MATCH-ONLY: tEntity_Weapon.h does not yet declare the point at +0x220.
		*(tPoint3 *)&record[7] = *(tPoint3 *)&field_0x1f8[0x28];
	}
}

extern tCRandomSequence g_0090be68;

tFx_PPDPulse* fn_00503dac();

// The float at +0x1c8 holds the kind of the pulse (in thousands) and its damage. While the pulse
// lasts, this moves its effects and sounds; at its end, it deals the damage, split over the shield
// facing the shooter and the two beside it.
// HYPOTHESIS: one place differs: the original reads the float at +0x1c8 twice, this once. Read twice
// (a const float &), its address takes ebx from the shooter, unless the shooter weighs a little more:
// one more use of it, or both effects at the end called through tFx_Base *& (then the if differs).
// FUNCTION: STARFLEETOP 0x0041d6bf
void tEntity_PPDFire::vfunction3()
{
	// MATCH-ONLY: the cast of +0x1c8; tEntity_Weapon.h does not yet declare the damage there.
	// The ints at +0x1f0 and +0x29c are the shot's effects.
	tPhysicalEntity *shooter = (tPhysicalEntity *)g_008e1060.fn_0042496f(field_0x1c4);
	tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(fTargetID);
	if (shooter && target)
	{
		// MATCH-ONLY: the duration local gives the original's separate load before the divide.
		double duration = field_0x1e8;
		float fraction = (g_0090bef0 - field_0x1e0) / duration;
		float total = *(float *)field_0x1c8;
		int kind = total * 0.001f;
		float damage = total - kind * 1000;
		float size;
		switch (kind)
		{
		case 0:
			size = 0.5f;
			break;
		case 1:
			size = fraction > 0.5 ? 0.5 : fraction;
			break;
		case 2:
			size = fraction < 0.5 ? 0.5 : fraction;
			break;
		}
		if (fraction >= 1.0f)
		{
			vfunction5();
			if (damage > 0.0f)
			{
				float centre;
				float side;
				if (damage > 2.0f)
				{
					centre = damage - 2.0f;
					side = 1.0f;
				}
				else if (damage == 2.0f)
				{
					centre = damage - 1.0f;
					side = 0.5f;
				}
				else
				{
					centre = damage;
					side = 0.0f;
				}
				tAngle direction = g_008e1060.fn_004245e1(target, shooter);
				if (g_008e1060.fn_004235fa(shooter->fID))
				{
					unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
					// MATCH-ONLY: slot 26 called through the vftable with an int as its last argument, the
					// member at +0x1d8 pushed whole; tPhysicalEntity::vfunction27 declares a char there.
					typedef void (tPhysicalEntity::*tSlot26)(int, short, unsigned, int, int);
					(target->*(*(tSlot26 **)target)[26])(field_0x1c4, direction, centre, seed, field_0x1d8);
					if (side > 0.0f)
					{
						seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
						target->vfunction27(field_0x1c4, (direction + 0x555) & 0x1fff, side, seed, 0);
						seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
						target->vfunction27(field_0x1c4, (direction - 0x555) & 0x1fff, side, seed, 0);
					}
				}
			}
			tFx_Base *&pulse = *(tFx_Base **)&field_0x29c;
			if (pulse)
			{
				pulse->vfunction10();
				pulse = 0;
			}
		}
		else
		{
			if (!field_0x248)
			{
				if (damage > 0.0f)
					field_0x29c = (int)fn_00503dac();
				field_0x248 = true;
			}
			if (field_0x1f0)
			{
				tPoint3 from = shooter->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
				tPoint3 to = target->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
				if (damage == 0.0f)
				{
					tPoint3 jitter;
					jitter.x = (int)((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(1);
					jitter.y = (int)((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(1);
					jitter.z = 0.0f;
					float phase = 0.5f - fraction;
					float swing = phase * 2.0f;
					tPoint3 offset(swing * field_0x290, swing * field_0x294, 0.0f);
					float scale = (0.5 - fabs(phase)) * 2.0;
					to += offset + jitter * scale;
					if (shooter->fID != -1)
					{
						int &handle = field_0x2a0;
						if (handle == 0)
							handle = g_0084b47c->vfunction7(0x1b, shooter->fID);
					}
					if (target->fID != -1)
					{
						int &handle = field_0x2a4;
						if (handle == 0)
							handle = g_0084b47c->vfunction7(0x1b, target->fID);
					}
					size = -size;
				}
				((tFx_Base *)field_0x1f0)->vfunction12(from, to, size);
				((tFx_Base *)field_0x1f0)->vfunction13();
				if (field_0x29c)
				{
					((tFx_Base *)field_0x29c)->vfunction12(from, to, field_0x1e8);
					((tFx_Base *)field_0x29c)->vfunction13();
					if (shooter->fID != -1 && (!field_0x2a8 || !g_0084b47c->vfunction5(field_0x2a8)))
					{
						if (field_0x2a8)
							g_0084b47c->vfunction8(field_0x2a8);
						tID id = shooter->fID;
						field_0x2a8 = g_0084b47c->vfunction7(0x1c, id);
					}
					if (target->fID != -1 && (!field_0x2b4 || !g_0084b47c->vfunction5(field_0x2b4)))
					{
						if (field_0x2b4)
							g_0084b47c->vfunction8(field_0x2b4);
						tID id = target->fID;
						field_0x2b4 = g_0084b47c->vfunction7(0x1d, id);
					}
				}
			}
		}
	}
	else
		vfunction5();
}
