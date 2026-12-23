#include "unsorted/tFx_PPDWave.h"

void fn_00502b0a();
extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x00502b35
tFx_PPDWave::tFx_PPDWave()
{
	field_0e = 1;
	fn_00502b0a();
	field_20 = g_0092f61c;
	field_24.mSet(0.0f, 0.0f, 0.0f);
	field_30.mSet(0.0f, 0.0f, 0.0f);
	field_3c = 0.0f;
	field_44 = 1;
}

// FUNCTION: STARFLEETOP 0x00502b9c
void tFx_PPDWave::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_24 = p;
	field_30 = p2;
	field_3c = a;
	tPoint3 d = field_30 - field_24;
	if (field_3c < 0.0f)
	{
		field_3c = -field_3c;
		field_44 = 1;
	}
	else
		field_44 = 0;
	field_10 = d.mLength() * 0.5f;
	field_14 = (field_24 + field_30) * 0.5f;
}
