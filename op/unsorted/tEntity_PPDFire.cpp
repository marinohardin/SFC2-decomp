//	tEntity_PPDFire.cpp: tEntity_PPDFire, a weapon entity.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tEntity_Weapons.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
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

// FUNCTION: STARFLEETOP 0x0041d4bf ??_GtEntity_PPDFire@@UAEPAXI@Z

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
