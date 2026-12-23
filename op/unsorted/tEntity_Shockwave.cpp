//	tEntity_Shockwave.cpp: tEntity_Shockwave, a shockwave entity.

#include "unsorted/tEntity.h"
#include "unsorted/tFx_Base.h"
// The class is in unsorted/tEntity_Shockwave.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Shockwave.h"
#include "unsorted/tFx_Shockwave.h"
#include "unsorted/tFx_Shockwave2.h"

// The clock, in seconds.
extern double g_0090bef0;

float frand();
class tFx_NatExplosion;
tFx_NatExplosion *fn_004feff3();
tFx_Shockwave2 *fn_00506f07();
tFx_Shockwave *fn_00505d0a();

// FUNCTION: STARFLEETOP 0x00420a26
tEntity_Shockwave::tEntity_Shockwave()
{
	fClassification |= 0x80;
	switch ((int)(frand() * 3.0f) & 3)
	{
	// HYPOTHESIS: tFx_NatExplosion derives from tFx_Base; it has no header yet.
	case 2:
		field_0x90 = (tFx_Base *)fn_004feff3();
		break;
	default:
		field_0x90 = (tFx_Base *)fn_004feff3();
		break;
	case 1:
		field_0x90 = fn_00506f07();
		break;
	case 0:
		field_0x90 = fn_00505d0a();
		break;
	}
	if (field_0x90)
		fRadius = field_0x90->vfunction14();
	field_0x88 = g_0090bef0;
	field_0x94 = 0.0f;
}
// FUNCTION: STARFLEETOP 0x00420ab0
int tEntity_Shockwave::vfunction18()
{
	return 5;
}
// FUNCTION: STARFLEETOP 0x00420ab4
// FUNCTION: STARFLEETOP 0x00420ad0
tEntity_Shockwave::~tEntity_Shockwave()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}
void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int, void *, tSFCStream &s, unsigned char mode, char *);
void fn_0040eb35(float *, tSFCStream &s, unsigned char mode, char *);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x00420b1d
void tEntity_Shockwave::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity shockwave:", s, mode);
	fn_0040e689(s);
	fn_0040ec85(8, &field_0x88, s, mode, "fBirthTime");
	fn_0040eb35(&field_0x94, s, mode, "fScale");
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x00420b81
void tEntity_Shockwave::vfunction3()
{
	field_0x94 = g_0090bef0 - field_0x88;
	if (field_0x94 >= 1.0f)
		vfunction5();
	if (field_0x90)
		field_0x90->vfunction12(fCurrPos, fCurrPos, field_0x94);
}

// FUNCTION: STARFLEETOP 0x00420d52
void tEntity_Shockwave::vfunction22(unsigned aIndex, void *aRecord)
{
	if (aIndex < vfunction21())
	{
		int32 *record = (int32 *)aRecord;
		record[0] = 1;
		*(tPoint3 *)&record[4] = fCurrPos;
		double elapsed = g_0090bef0 - field_0x88;
		float value;
		if (elapsed >= 0.0)
		{
			value = (1.0f - (float)elapsed * 10.0f) * 500.0f;
			if (value <= 0.0f)
				value = 0.0f;
		}
		else
			value = 0.0f;
		((float *)record)[10] = value;
		*(tPoint3 *)&record[7] = tPoint3(1.0f, 1.0f, 1.0f);
	}
}

// FUNCTION: STARFLEETOP 0x00421671
float tEntity_Shockwave::vfunction14()
{
	return field_0x94 * fRadius;
}
