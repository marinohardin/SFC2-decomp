// Unit:      unsorted/tFx_Drone.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#define tvectormath_spark_members
#include "unsorted/tFx_Drone.h"

tObject_00413a8d_arg *fn_0042f39a(const char *aName);
void fn_004ef881();	// HYPOTHESIS: the signature (called with no arguments, its result unused)
extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x004ef0bd
tFx_Drone::tFx_Drone(int a)
{
	field_350 = fn_0042f39a("assets/models/missile/missile.mod");
	fn_004ef881();
	field_348 = -1;
	field_0e = 1;
	field_3c = true;
	field_3d = true;
	field_34c = g_0092f61c;
	switch (a)
	{
	case 0:
		field_44 = 0;
		break;
	case 1:
		field_44 = 2;
		break;
	case 3:
		field_44 = 4;
		break;
	case 5:
		field_44 = 3;
		break;
	case 2:
		field_44 = 1;
		break;
	default:
		field_44 = 1;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004ef160
// FUNCTION: STARFLEETOP 0x004ef17c
tFx_Drone::~tFx_Drone()
{
	if (field_350)
		field_350->vfunction1();
}

extern float g_009339a4;
extern const float g_007a99bc;
extern void (*g_p008ac574)(float, float *);

// FUNCTION: STARFLEETOP 0x004f0760
void tFx_Drone::vfunction13()
{
	float now = g_0092f61c;
	if (!field_3c)
	{
		field_40 = now - field_34c;
		if (field_40 >= g_009339a4)
			field_3d = false;
		else
			field_40 = 1.0f - field_40 / g_009339a4;
		return;
	}

	field_40 = 1.0f;
	if (field_348 < 0)
	{
		for (int i = 0; i < 64; ++i)
			field_48[i] = field_20;
		field_34c = now;
		field_348 = 0;
	}
	else
	{
		while (now - field_34c > g_007a99bc)
		{
			field_48[field_348++] = field_20;
			field_348 &= 63;
			field_34c += g_007a99bc;
		}
	}

	field_14.mSet(0.0f, 0.0f, 0.0f);
	for (int j = 0; j < 64; ++j)
		field_14 += field_48[j];
	field_14 /= 64.0f;

	field_10 = 0.0f;
	for (int k = 0; k < 64; ++k)
	{
		tPoint3 offset = field_48[k] - field_14;
		float d = offset * offset;
		if (d > field_10)
			field_10 = d;
	}
	g_p008ac574(field_10, &field_10);
}

// FUNCTION: STARFLEETOP 0x005040b7
void tFx_Drone::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_20 = p;
	field_2c = p2;
	field_38 = a;
}
