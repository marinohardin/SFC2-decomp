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
