//	tEntity_ADDBlast.cpp: tEntity_ADDBlast, an ADD blast entity.

#include "Source/entity/entity_physical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tFx_ADDBlast.h"
#include "unsorted/tFx_MineBlast.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tAuctionItem.h"

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;
// HYPOTHESIS: the float 2500000.0 at 0x00797418, the blast's growth time in clock units.
extern float g_00797418;
extern tEntityMgr g_008e1060;
tFx_MineBlast *fn_004fe786(float aValue);
tFx_ADDBlast *fn_004ecc82(float aValue);
// HYPOTHESIS: the double at 0x00797408, a factor on the growth time.
extern double g_00797408;

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tEntity_ADDBlast : public tEntity
{
public:
	tEntity_ADDBlast();
	virtual ~tEntity_ADDBlast();
	virtual void vfunction3();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual float vfunction14();
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
	virtual void vfunction22(unsigned aIndex, void *aRecord);
	virtual void vfunction23();	// HYPOTHESIS: slots 23 and 24 are placeholders that keep the vftable order
	virtual void vfunction24();
	virtual void vfunction25(int param_1);

	double field_0x88;	// HYPOTHESIS: the time of construction
	tFx_ADDBlast *field_0x90;
	tFx_MineBlast *field_0x94;
	float field_0x98;	// HYPOTHESIS: a scale on the radius; slot 14 returns the product
	tID field_0x9c;	// HYPOTHESIS: the entity the blast damages, once
	tID field_0xa0;	// HYPOTHESIS: the entity that fired, passed as the damage's source
	int field_0xa4;	// HYPOTHESIS: a 4-byte value; slot 25 stores its argument here
};

// MATCH-ONLY: the local holding the time gives the original's order of the return value's
// load and the last store.
// FUNCTION: STARFLEETOP 0x00420dce
tEntity_ADDBlast::tEntity_ADDBlast()
{
	fClassification |= 0x80;
	field_0x90 = fn_004ecc82(g_00797418 * g_00797408);
	if (field_0x90)
		fRadius = field_0x90->vfunction14();
	field_0x94 = 0;
	double now = g_00c7c148;
	field_0x88 = now;
	field_0x98 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x00420e46
int tEntity_ADDBlast::vfunction18()
{
	return 7;
}

// FUNCTION: STARFLEETOP 0x00420e4a
// FUNCTION: STARFLEETOP 0x00420e66
tEntity_ADDBlast::~tEntity_ADDBlast()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
	if (field_0x94)
	{
		field_0x94->vfunction10();
		field_0x94 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00420ecb
void tEntity_ADDBlast::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity ADDBlast:", s, mode);
	fn_0040e689(s);
	fn_0040ec85(8, &field_0x88, s, mode, "fBirthTime");
	fn_0040eb35(&field_0x98, s, mode, "fScale");
	fn_0040e691(s);
}

// HYPOTHESIS: one-line setters the linker shares, also in slots 23 and 24 of the blast's
// vftable; defined on the class their callers name.
// FUNCTION: STARFLEETOP 0x00420f2f
void tAuctionItem::fn_00420f2f( int value )
{
	fInt_9c = value;
}

// FUNCTION: STARFLEETOP 0x00420f3c
void tAuctionItem::fn_00420f3c( int32u value )
{
	fInt_a0 = value;
}

// FUNCTION: STARFLEETOP 0x00420f49
void tEntity_ADDBlast::vfunction25(int param_1)
{
	field_0xa4 = param_1;
}

// FUNCTION: STARFLEETOP 0x00420f56
void tEntity_ADDBlast::vfunction3()
{
	field_0x98 = (g_00c7c148 - field_0x88) / g_00797418;
	if (field_0x98 >= 1.0f)
		vfunction5();
	tPhysicalEntity *owner = (tPhysicalEntity *)g_008e1060.fn_004249d3(field_0xa0);
	if (field_0x90 && owner)
		field_0x90->vfunction12(owner->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false), fCurrPos, field_0x98);
	if (field_0x94)
		field_0x94->vfunction12(fCurrPos, fCurrPos, field_0x98);
	if (field_0x9c > 0 && field_0x98 >= 0.25)
	{
		tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(field_0x9c);
		if (target && g_008e1060.fn_004235fa(field_0x9c))
			target->vfunction27(field_0xa0, 0, field_0xa4, 0, 0);
		if (!field_0x94 && field_0xa4 > 50)
		{
			field_0x94 = fn_004fe786(2.5f);
			if (field_0x94)
			{
				field_0x94->vfunction12(fCurrPos, fCurrPos, field_0x98);
				g_0084b47c->vfunction7(0x51, field_0x9c);
			}
		}
		field_0x9c = -1;
	}
}

// FUNCTION: STARFLEETOP 0x004210bc
float tEntity_ADDBlast::vfunction14()
{
	return field_0x98 * fRadius;
}

// +0x28 falls from 100 to 0 over the first quarter of the growth time.
// MATCH-ONLY: the lifetime local and the double age narrowed by a cast give the original's
// order of x87 instructions.
// FUNCTION: STARFLEETOP 0x004210c6
void tEntity_ADDBlast::vfunction22(unsigned aIndex, void *aRecord)
{
	if (aIndex < vfunction21())
	{
		int32 *record = (int32 *)aRecord;
		record[0] = 1;
		*(tPoint3 *)&record[4] = fCurrPos;
		double age = g_00c7c148 - field_0x88;
		float value;
		if (age >= 0.0)
		{
			float life = g_00797418;
			age /= life;
			value = (1.0f - (float)age * 4.0f) * 100.0f;
			if (value <= 0.0f)
				value = 0.0f;
		}
		else
			value = 0.0f;
		((float *)record)[10] = value;
		((tPoint3 *)&record[7])->mSet(1.0f, 0.25f, 0.25f);
	}
}
