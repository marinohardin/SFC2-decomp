#include <math.h>
#include "unsorted/tEntity_Seeker.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;
extern tEntityMgr g_008e1060;
// HYPOTHESIS: the float 2500000.0 at 0x00797428, the blast's growth time in clock units.
extern float g_00797428;
// HYPOTHESIS: the double at 0x00797408, clock units to seconds.
extern double g_00797408;
// HYPOTHESIS: the double at 0x00797420, pi.
extern double g_00797420;

// HYPOTHESIS: creates the blast effect, a tFx_HellboreBlast by name; the arguments are the
// duration, the target's ID, the offset from the target and the strength.
tFx_Base *fn_004f8057(float aTime, tID aTarget, tPoint3 aOffset, float aStrength);
extern "C" double fn_00737fa4(double);

// FUNCTION: STARFLEETOP 0x0042135f
tEntity_HellboreBlast::tEntity_HellboreBlast( tID aTarget, int aValue )
{
	tPoint3 offset(1.0f, 0.0f, 0.0f);
	fTargetID = aTarget;
	field_0x98 = aValue;
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(aTarget);
	if (ship)
	{
		int weakest = -1;
		int lowest;
		for (int i = 0; i < 6; i++)
		{
			int strength = ship->fn_00415672(i);
			if (weakest < 0 || strength < lowest)
			{
				weakest = i;
				lowest = strength;
			}
		}
		offset = tPoint3(sin(2.0 * g_00797420 * ((double)weakest * 0.16666667f)) * ship->vfunction14(), 0.0f,
			fn_00737fa4(2.0 * g_00797420 * ((double)weakest * 0.16666667f)) * ship->vfunction14());
	}
	fClassification |= 0x80;
	field_0x90 = fn_004f8057(g_00797428 * g_00797408, aTarget, offset, field_0x98 * 10);
	if (field_0x90)
		fRadius = field_0x90->vfunction14();
	fBirthTime = g_00c7c148;
	fScale = 0.0f;
}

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
