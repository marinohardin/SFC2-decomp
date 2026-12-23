#include "unsorted/tFx_ADDBlast.h"
#include "unsorted/t3DVisual.h"

extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x004ec345
tFx_ADDBlast::tFx_ADDBlast(void *a)
{
	field_0e = 1;
	fn_004ec2a9();
	field_20 = a;
	field_24 = g_0092f61c;
	field_28.mSet(0.0f, 0.0f, 0.0f);
	field_34.mSet(0.0f, 0.0f, 0.0f);
	field_40.mSet(0.0f, 0.0f, 0.0f);
	field_4c.mSet(0.0f, 0.0f, 0.0f);
	field_64 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004ec3ce
void tFx_Base::vfunction5()
{
	field_0d = 1;
}

// FUNCTION: STARFLEETOP 0x004ec3d3
float tFx_Base::vfunction8()
{
	return field_10;
}

// FUNCTION: STARFLEETOP 0x004ec3d7
bool tFx_Base::vfunction9()
{
	return field_0c == 0;
}

// FUNCTION: STARFLEETOP 0x004ec3e0
void tFx_Base::vfunction10()
{
	field_0c = 1;
}

// FUNCTION: STARFLEETOP 0x004ec3e5
void t3DVisual::vfunction9(int param_1, int param_2, int param_3)
{
}

// FUNCTION: STARFLEETOP 0x004ec5c3
void tFx_ADDBlast::vfunction13()
{
	tPoint3 delta = field_58 - field_28;
	field_10 = delta.mLength() * 0.5f;
}

// FUNCTION: STARFLEETOP 0x00504078
float t3DVisual::vfunction26()
{
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x005113b4
void tFx_Base::vfunction7(float a)
{
	field_10 = a;
}
