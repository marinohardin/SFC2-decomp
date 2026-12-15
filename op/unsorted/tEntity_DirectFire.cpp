#include "unsorted/tEntity_Weapons.h"
#include "unsorted/tEntityMgr.h"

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
