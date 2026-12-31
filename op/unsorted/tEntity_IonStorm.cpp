//	tEntity_IonStorm.cpp: tEntity_IonStorm, an ion storm entity.

#include <stdlib.h>
#include "Tiger/tvectormath.h"
#include "unsorted/tEntity_IonStorm.h"
#include "unsorted/tFx_IonStorm.h"

void fn_004bd431();











class fn_004fc73c_class;
fn_004fc73c_class* fn_004fcbc6();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0041272a
void fn_0041272a()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008e0a70; its name is not known.
// FUNCTION: STARFLEETOP 0x0041273b
tMatrix g_008e0a70;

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
