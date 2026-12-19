//	tEntity_Shockwave.cpp: tEntity_Shockwave, a shockwave entity.

#include "unsorted/tEntity.h"
#include "unsorted/tFx_Base.h"
// The class is in unsorted/tEntity_Shockwave.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Shockwave.h"

// The clock, in seconds.
extern double g_0090bef0;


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
