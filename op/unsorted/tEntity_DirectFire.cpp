#include "unsorted/tEntity_Weapons.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_0069B000.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_0041d396_owner.h"
#include "unsorted/tFx_Base.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/tETrait_Explosion.h"

int fn_0040fe6c(const char *name);

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040eafc(unsigned char *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041ca85
tEntity_DirectFire::tEntity_DirectFire()
{
	// MATCH-ONLY: the cast of +0x1f8; tEntity_Weapon.h does not yet declare the point there.
	fClassification |= 0x40;
	fProperties |= 5;
	field_0x248 = 0;
	((tPoint3 *)field_0x1f8)->mSet(0.0f, 0.0f, 0.0f);
	field_0x249 = false;
	field_0x24a.mSet(0.0f, 0.0f, 0.0f);
	field_0x256 = false;
	field_0x258 = 0;
}

// FUNCTION: STARFLEETOP 0x0041cae2
int tEntity_DirectFire::vfunction18()
{
	return 9;
}

// HYPOTHESIS: the ints at +0x1f0 and +0x1f4 are the shot's effects (tFx_Base); slot 10 ends them.
// FUNCTION: STARFLEETOP 0x0041cae6
// FUNCTION: STARFLEETOP 0x0041cb02
tEntity_DirectFire::~tEntity_DirectFire()
{
	tFx_Base *&beam = *(tFx_Base **)&field_0x1f0;
	if (beam)
	{
		beam->vfunction10();
		beam = 0;
	}
	tFx_Base *&flash = *(tFx_Base **)&field_0x1f4;
	if (flash)
	{
		flash->vfunction10();
		flash = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0041cb67
void tEntity_DirectFire::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity_Weapon::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity direct Fire:", s, mode);
	fn_0040e689(s);
	fn_0040eafc(&field_0x248, s, mode, "fHitShip");
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x0041cbb6
tPoint3 fn_0041cbb6(const tPoint3 &aPoint, float aAmount)
{
	tPoint3 point = aPoint;
	point.x += frand() * aAmount;
	point.y += frand() * aAmount;
	point.z += frand() * aAmount;
	return point;
}

// HYPOTHESIS: picks a point on a ship: the hardpoint (+0x137) of a random weapon that bears on the
// target, or the zero point. The more weapons bear, the likelier the call to the systems' slot 156,
// which returns the address of a named point of the model; the original drops that result.
// FUNCTION: STARFLEETOP 0x0041cc0a
tPoint3 fn_0041cc0a(tShipSystems *aSystems, tEntity *aTarget, short param_3)
{
	tPoint3 point(0.0f, 0.0f, 0.0f);
	bool bears[25];
	tBaseWeapon **weapons = (tBaseWeapon **)aSystems->vfunction58();
	int count = 0;
	for (int i = 0; i < 25; i++)
	{
		if (weapons[i] != 0 && weapons[i]->vfunction132((int)aTarget))
		{
			count++;
			bears[i] = true;
		}
		else
			bears[i] = false;
	}
	float chance;
	if (count > 0)
		chance = (float)count / ((float)count + 3.0f);
	else
		chance = 0.0f;
	if (frand() > chance)
	{
		fn_0090be9c_type *source = g_0090be9c;
		int pick = (double)source->vfunction7() * count / (double)source->field_20;
		for (int j = 0; j < 25; j++)
		{
			if (weapons[j] != 0 && bears[j] == true)
			{
				if (--pick <= 0)
				{
					// HYPOTHESIS: the original copies the point through a temporary, as an inlined
					// accessor that returns it by value would.
					point = tPoint3(*(tPoint3 *)&weapons[j]->pad_136[0x137 - 0x136]);
					break;
				}
			}
		}
	}
	else
		aSystems->vfunction157(param_3);
	return point;
}

extern double g_0090bef0;
extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;

int fn_00454339(short);
// HYPOTHESIS: returns the point changed by the amount; 0x0041cd78 passes 0.5.
tPoint3 fn_0041cbb6(const tPoint3 &aPoint, float aAmount);

// FUNCTION: STARFLEETOP 0x0041cd31
void tEntity_DirectFire::fn_0041cd31(tEntity *aShip, const tPoint3 &aPoint, int aDamage, tAngle aAngle)
{
	tETrait_Explosion *trait = (tETrait_Explosion *)fn_0040fe6c("tETrait_Explosion");
	if (trait != 0)
	{
		float scale = aShip->vfunction14() * 0.25f;
		trait->vfunction5(1, (tPoint3 *)&aPoint, &scale);
		aShip->vfunction19(trait);
	}
}

// HYPOTHESIS: chooses the point of the target the shot hits: with the shield facing the shooter up,
// a point on the target's radius, up to 400 angle units either side of the shooter's direction;
// otherwise a point 0x0041cc0a picks on the ship. The original pushes the angle unextended:
// 0x00454339 and 0x0041cc0a take a tAngle (a short).
// FUNCTION: STARFLEETOP 0x0041cd78
void tEntity_DirectFire::fn_0041cd78()
{
	// MATCH-ONLY: the casts of +0x1f8; tEntity_Weapon.h does not yet declare the point there.
	field_0x256 = true;
	tEntity *shooter = (tEntity *)g_008e1060.fn_0042496f(field_0x1c4);
	tEntity *target = (tEntity *)g_008e1060.fn_004249d3(fTargetID);
	field_0x258 = g_008e1060.fn_004245e1(target, shooter);
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(target);
	if (ship)
	{
		tObject_00416d41_ad4 *systems = ship->field_ad4;
		tShieldGroup *shields = (tShieldGroup *)systems->vfunction93();
		if (shields)
		{
			int facing = fn_00454339(field_0x258);
			int index = 0;
			while (facing)
			{
				facing >>= 1;
				index++;
			}
			if (shields->vfunction98(index - 1) > 0)
			{
				field_0x249 = true;
				field_0x258 = g_0090be9c->fn_004105b4() * 800.0f - 400.0f + field_0x258;
				*(tPoint3 *)field_0x1f8 = tPoint3(Cosine(field_0x258), 0.0f, Sine(field_0x258));
				// HYPOTHESIS: the factor of one; the compiler drops the multiplication, but only with it
				// does the call's `this` load come after its last push, as in the original.
				*(tPoint3 *)field_0x1f8 = *(tPoint3 *)field_0x1f8 * (ship->vfunction14() * 1.0f);
			}
			else
			{
				*(tPoint3 *)field_0x1f8 = fn_0041cc0a((tShipSystems *)systems, shooter, field_0x258);
				*(tPoint3 *)field_0x1f8 = fn_0041cbb6(*(tPoint3 *)field_0x1f8, 0.5f);
			}
		}
		else
		{
			*(tPoint3 *)field_0x1f8 = fn_0041cc0a((tShipSystems *)systems, shooter, field_0x258);
			*(tPoint3 *)field_0x1f8 = fn_0041cbb6(*(tPoint3 *)field_0x1f8, 0.5f);
		}
	}
}

// HYPOTHESIS: one place differs, by two bytes. The original loads the duration, divides with
// fdivr st, st(1) and then drops the elapsed time (fstp st(1)); this copies the elapsed time first.
// 0x0041d2ab gets those three instructions from `elapsed /= duration` in a later block than the one
// that sets `elapsed`, after a test of it; here no test stands between the two. Tried, all giving
// fdivp or fdiv from memory: a separate quotient; the quotient written twice; an inline function
// for it, or for the duration; `elapsed` reused for the time since +0x260; an empty test of it. With
// `elapsed / duration` written twice, both locals stay on the FPU stack and are dropped after it.
// Also fdivp, two bytes short: `elapsed /= duration` in a do-while(0) or under a constant local's
// test, with `elapsed` a float, set through a float cast or cast in a statement of its own, copied
// first to `fraction`, or divided by `duration * 1.0f`. A float cast of the divisor, local or member,
// gives fxch, fld st(1), fdivp: the duration stays on the stack in place of the elapsed time.
// Also fdivp: the quotient stored in the duration's local, or `/=` through a reference to `elapsed`.
// The original's fdivr st, st(1) comes only when `elapsed` has a second use after the division:
// `elapsed / duration` and then `elapsed / field_0x1e8` give it, but divide twice and keep the
// quotient in memory. Both written with the member give one fdiv from memory.
// FUNCTION: STARFLEETOP 0x0041cf1d
void tEntity_DirectFire::vfunction3()
{
	// MATCH-ONLY: the casts of +0x1c8, +0x1cc and +0x1f8; tEntity_Weapon.h does not yet declare the
	// damage and the points there. The ints at +0x1f0 and +0x1f4 are the shot's effects.
	tPhysicalEntity *shooter = (tPhysicalEntity *)g_008e1060.fn_0042496f(field_0x1c4);
	tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(fTargetID);
	if (!shooter || (!target && !field_0x256))
	{
		vfunction5();
		return;
	}
	if (!field_0x256)
		fn_0041cd78();
	// HYPOTHESIS: the types of the three locals. The original tests a float copy of the quotient
	// against 1.0 and the quotient itself against 0.165, so the quotient is a double.
	double elapsed = g_0090bef0 - field_0x1e0;
	double duration = field_0x1e8;
	// MATCH-ONLY: the cast; the original keeps the elapsed time on the FPU stack until after the
	// division, and without the cast the division pops it.
	elapsed = (float)elapsed / duration;
	float fraction = elapsed;
	if (fraction >= 1.0f)
	{
		vfunction5();
		return;
	}
	if (!field_0x248 && *(float *)&field_0x1c8[0x0] > 0.0f && elapsed >= 0.165)
	{
		field_0x248 = true;
		if (!field_0x249)
		{
			tEntity *ship = g_008e1060.fn_004249c0(target);
			if (ship)
				fn_0041cd31(ship, *(tPoint3 *)&field_0x1f8[0x0], *(float *)&field_0x1c8[0x0], field_0x258);
		}
		if (g_008e1060.fn_004235fa(shooter->fID))
		{
			unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
			if (target)
				target->vfunction27(field_0x1c4, field_0x258, *(float *)&field_0x1c8[0x0], seed, field_0x1d8);
		}
	}
	if (field_0x1f0)
	{
		tPoint3 from;
		shooter->vfunction28(true)->mTransform(from, *(tPoint3 *)&field_0x1c8[0x4]);
		tPoint3 to(0.0f, 0.0f, 0.0f);
		if (target)
		{
			// HYPOTHESIS: 0x0041d396 is a member of this class or its base; its unit declares
			// it on a class of its own.
			if (((fn_0041d396_owner *)this)->fn_0041d396())
				to = target->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			else
				target->vfunction28(true)->mTransform(to, *(tPoint3 *)&field_0x1f8[0x0]);
			((tFx_Base *)field_0x1f0)->vfunction12(from, to, fraction);
			field_0x24a = to;
			field_0x260 = g_0090bef0;
		}
		else
		{
			// The target is gone: the end of the beam moves on from where it last was.
			tPoint3 point = field_0x24a;
			point = point - from;
			double since = g_0090bef0 - field_0x260;
			since *= 60.0;
			since += 1.0;
			float scale = since;
			point = point * scale;
			point = point + from;
			((tFx_Base *)field_0x1f0)->vfunction12(from, point, fraction);
		}
		((tFx_Base *)field_0x1f0)->vfunction13();
	}
	if (field_0x1f4)
	{
		float value = (g_0090bef0 - field_0x1e0) / field_0x1e8;
		tPoint3 from;
		shooter->vfunction28(true)->mTransform(from, *(tPoint3 *)&field_0x1c8[0x4]);
		((tFx_Base *)field_0x1f4)->vfunction12(from, from, value);
		((tFx_Base *)field_0x1f4)->vfunction13();
	}
}

// FUNCTION: STARFLEETOP 0x0041d280
int tEntity_DirectFire::vfunction21()
{
	double elapsed = g_0090bef0 - field_0x1e0;
	double duration = field_0x1e8;
	// HYPOTHESIS: the quotient is a float; the original compares a copy of it and pops it.
	float fraction = elapsed / duration;
	if (fraction < 0.12375)
		return 1;
	return 2;
}

// FUNCTION: STARFLEETOP 0x0041d2ab
void tEntity_DirectFire::vfunction22(unsigned aIndex, void *aRecord)
{
	if (aIndex < vfunction21())
	{
		int32 *record = (int32 *)aRecord;
		record[0] = 5;
		tPhysicalEntity *entity;
		tPoint3 *offset;
		// HYPOTHESIS: the entity manager's lookup returns tPhysicalEntity; slot 29 transforms
		// a point by the entity's matrix. MATCH-ONLY: tEntity_Weapon.h does not yet declare
		// the points at +0x1cc and +0x1f8.
		if (aIndex == 0)
		{
			entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(field_0x1c4);
			offset = (tPoint3 *)&field_0x1c8[0x4];
		}
		else
		{
			entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(fTargetID);
			offset = (tPoint3 *)&field_0x1f8[0x0];
		}
		tPoint3 point = *offset;
		if (entity != 0)
			*(tPoint3 *)&record[4] = entity->vfunction30(point);
		double elapsed = g_0090bef0 - field_0x1e0;
		float value;
		if (elapsed >= 0.0)
		{
			double duration = field_0x1e8;
			elapsed /= duration;
			value = (1.0f - (float)elapsed) * 5.0f;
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
