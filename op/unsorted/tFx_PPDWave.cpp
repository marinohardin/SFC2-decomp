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
