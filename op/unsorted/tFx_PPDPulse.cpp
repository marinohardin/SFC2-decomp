#include "unsorted/tFx_PPDPulse.h"

void fn_00503354();
extern double g_0090bef0;

// FUNCTION: STARFLEETOP 0x00503474
tFx_PPDPulse::tFx_PPDPulse()
{
	field_0e = 1;
	fn_00503354();
	double now = g_0090bef0;
	field_20 = now;
	field_28.mSet(0.0f, 0.0f, 0.0f);
	field_34.mSet(0.0f, 0.0f, 0.0f);
	field_40 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x005034d8
void tFx_PPDPulse::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_28 = p;
	field_34 = p2;
	field_40 = a;
	tPoint3 d = field_34 - field_28;
	field_10 = d.mLength() * 0.5f;
	field_14 = (field_28 + field_34) * 0.5f;
}
