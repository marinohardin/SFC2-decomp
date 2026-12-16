#include "unsorted/tEntity_Seeker.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tEntityMgr.h"

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x004214be
int tEntity_HellboreBlast::vfunction18()
{
	return 8;
}

// FUNCTION: STARFLEETOP 0x004214c2
// FUNCTION: STARFLEETOP 0x004214de
tEntity_HellboreBlast::~tEntity_HellboreBlast()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0042152b
void tEntity_HellboreBlast::vfunction5()
{
	if (field_0x90)
		field_0x90->vfunction11();
	if (fIsAlive)
		fIsAlive = 0;
}

// FUNCTION: STARFLEETOP 0x00421549
void tEntity_HellboreBlast::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity HellboreBlast:", s, mode);
	fn_0040e689(s);
	fn_0040ec85(8, &fBirthTime, s, mode, "fBirthTime");
	fn_0040eb35(&fScale, s, mode, "fScale");
	fn_0040e691(s);
}

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;
extern tEntityMgr g_008e1060;
// HYPOTHESIS: the float 2500000.0 at 0x00797428, the blast's growth time in clock units.
extern float g_00797428;

// FUNCTION: STARFLEETOP 0x004215ad
void tEntity_HellboreBlast::vfunction3()
{
	tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(fTargetID);
	fScale = (g_00c7c148 - fBirthTime) / g_00797428;
	if (fScale >= 1.0f)
		vfunction5();
	if (field_0x90)
	{
		tPoint3 from = fCurrPos;
		tPoint3 to(0.0f, 0.0f, 0.0f);
		if (target)
			to = target->vfunction29(to, false);
		else
			to = from;
		field_0x90->vfunction12(from, to, fScale);
	}
}

// FUNCTION: STARFLEETOP 0x0042167f
void tEntity_HellboreBlast::vfunction22(unsigned aIndex, void *aRecord)
{
	if (aIndex < vfunction21())
	{
		int32 *record = (int32 *)aRecord;
		record[0] = 5;
		tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_0042496f(fTargetID);
		if (target)
			*(tPoint3 *)&record[4] = target->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
		double elapsed = g_00c7c148 - fBirthTime;
		float value;
		if (elapsed >= 0.0)
		{
			value = (1.0f - (float)(elapsed / g_00797428) * 4.0f) * 100.0f;
			if (value <= 0.0f)
				value = 0.0f;
		}
		else
			value = 0.0f;
		((float *)record)[10] = value;
		*(tPoint3 *)&record[7] = tPoint3(1.0f, 1.0f, 0.0f);
	}
}
