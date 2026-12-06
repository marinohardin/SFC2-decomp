#include "unsorted/tEntity.h"

// HYPOTHESIS: the effect object the entity keeps, taken to be tFx_MineBlast from the names, as
// tEntity_Corpses keeps a tFx_Corpses; only the slots up to the last one called (offset 0x34)
// are declared.
class tFx_MineBlast
{
public:
	virtual ~tFx_MineBlast();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	// HYPOTHESIS: takes the entity's position twice and its scale.
	virtual void vfunction12(const tPoint3 &aFrom, const tPoint3 &aTo, float aScale);
	virtual void vfunction13();
	// HYPOTHESIS: returns a float the constructor stores in fRadius.
	virtual float vfunction14();
};

// HYPOTHESIS: makes the effect object from a float, taken to be its size; the types are read
// from the constructor's use only.
tFx_MineBlast *fn_004fe786(float aValue);

// HYPOTHESIS: a float and a double at fixed addresses whose product is passed to 0x004fe786.
extern float g_0079741c;
extern double g_00797408;
// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// HYPOTHESIS: only the members the constructor, destructor and slot 11 use are declared. The destructor
// calls ~tEntity (0x0040ffc9), so the base is tEntity.
class tEntity_MineBlast : public tEntity
{
public:
	tEntity_MineBlast();
	virtual ~tEntity_MineBlast();
	virtual void vfunction3();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual void vfunction22(unsigned aIndex, void *aRecord);

	double field_0x88;	// HYPOTHESIS: the time of construction
	tFx_MineBlast *field_0x90;
	float field_0x94;
};

// FUNCTION: STARFLEETOP 0x0042114e
tEntity_MineBlast::tEntity_MineBlast()
{
	fClassification |= 0x80;
	field_0x90 = fn_004fe786(g_0079741c * g_00797408);
	if (field_0x90)
		fRadius = field_0x90->vfunction14();
	field_0x88 = g_00c7c148;
	field_0x94 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004211bf
// FUNCTION: STARFLEETOP 0x004211db
tEntity_MineBlast::~tEntity_MineBlast()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00421228
void tEntity_MineBlast::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity MineBlast:", s, mode);
	fn_0040e689(s);
	fn_0040ec85(8, &field_0x88, s, mode, "fBirthTime");
	fn_0040eb35(&field_0x94, s, mode, "fScale");
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x0042128c
void tEntity_MineBlast::vfunction3()
{
	field_0x94 = (g_00c7c148 - field_0x88) / g_0079741c;
	if (field_0x94 >= 1.0f)
		vfunction5();
	if (field_0x90)
		field_0x90->vfunction12(fCurrPos, fCurrPos, field_0x94);
}

// HYPOTHESIS: the record is filled through casts, as its type is not declared; the value at
// +0x28 falls from 100 to 0 over the first quarter of the lifetime.
// MATCH-ONLY: the lifetime local and the double age narrowed by a cast give the original's
// order of x87 instructions.
// FUNCTION: STARFLEETOP 0x004212d7
void tEntity_MineBlast::vfunction22(unsigned aIndex, void *aRecord)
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
			float life = g_0079741c;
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
