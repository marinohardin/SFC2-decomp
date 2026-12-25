#include "unsorted/tFx_ESGImpact.h"

void fn_004f1c94();

// FUNCTION: STARFLEETOP 0x004f1d61
tFx_ESGImpact::tFx_ESGImpact(float a)
{
	field_38 = 0.0f;
	field_3c = a;
	fn_004f1c94();
}

// FUNCTION: STARFLEETOP 0x004f1da2
void tFx_ESGImpact::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	if (!field_0d)
		field_2c = p2;
	vfunction5();
	field_20 = p;
	field_40 = field_2c - field_20;
	float length = field_40.mLength();
	field_40.mNormalize();
	tPoint3 offset = field_40 * field_3c;
	field_40 = field_40 * length;
	field_40 = field_40 + field_20 - offset;
	field_38 = a;
}
