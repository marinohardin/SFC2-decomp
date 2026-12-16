// Unit:      unsorted/tFx_MineBlast.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
#include "unsorted/tFx_MineBlast.h"

extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x004fe28d
tFx_MineBlast::tFx_MineBlast(float aScale)
{
	field_0e = 1;
	fn_004fe1f1();
	field_60 = aScale;
	field_64 = g_0092f61c;
	field_68.mSet(0.0f, 0.0f, 0.0f);
	field_74 = 0.0f;
}
