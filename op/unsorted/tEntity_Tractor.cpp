#include "Source/entity/tEntity_Tractor.h"

tFx_Tractor* fn_0050786e();

// FUNCTION: STARFLEETOP 0x0041bb65
// The effect is created in the initializer list: the vtable store follows it.
tEntity_Tractor::tEntity_Tractor(tID aEntity, tID aTarget)
	: field_0x90(fn_0050786e())
{
	field_0xb0 = -1.0;
	field_0x9c = aTarget;
	field_0xac = aEntity;
}

// FUNCTION: STARFLEETOP 0x0041bbbf
int tEntity_Tractor::vfunction18()
{
	return 0x10;
}

// FUNCTION: STARFLEETOP 0x0041bbc3
// FUNCTION: STARFLEETOP 0x0041bbdf
tEntity_Tractor::~tEntity_Tractor()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0051a92b
float tEntity_Tractor::vfunction14()
{
	return 0.0f;
}
