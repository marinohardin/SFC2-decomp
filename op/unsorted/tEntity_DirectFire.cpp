#include "unsorted/tEntity_Weapons.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_0069B000.h"
#include "unsorted/fn_0090be9c_type.h"

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040eafc(unsigned char *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041cae2
int tEntity_DirectFire::vfunction18()
{
	return 9;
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

// HYPOTHESIS: picks a point on a ship: the hardpoint (+0x137) of a random weapon that bears on the
// target, or the zero point. The more weapons bear, the likelier the call to the systems' slot 156,
// which returns the address of a named point of the model; the original drops that result.
// FUNCTION: STARFLEETOP 0x0041cc0a
tPoint3 fn_0041cc0a(tShipSystems *aSystems, tEntity *aTarget, int param_3)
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
