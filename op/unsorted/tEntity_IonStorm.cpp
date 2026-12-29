//	tEntity_IonStorm.cpp: tEntity_IonStorm, an ion storm entity.

#include "unsorted/tEntity_IonStorm.h"
#include "unsorted/tFx_IonStorm.h"











class fn_004fc73c_class;
fn_004fc73c_class* fn_004fcbc6();

// FUNCTION: STARFLEETOP 0x0041274d
tEntity_IonStorm::tEntity_IonStorm()
	: field_0x88((tFx_IonStorm *)fn_004fcbc6())
{
	fProperties |= 1;
	field_0x88->vfunction12(fCurrPos, fCurrPos, 1.0f);
	fRadius = field_0x88->vfunction14();
}

// FUNCTION: STARFLEETOP 0x004127c7
void tEntity_IonStorm::vfunction3()
{
	if (field_0x88)
		field_0x88->vfunction12(fCurrPos, fCurrPos, 1.0f);
}

// FUNCTION: STARFLEETOP 0x004127ab
// FUNCTION: STARFLEETOP 0x004127e4
tEntity_IonStorm::~tEntity_IonStorm()
{
	if (field_0x88)
	{
		field_0x88->vfunction10();
		field_0x88 = 0;
	}
}
