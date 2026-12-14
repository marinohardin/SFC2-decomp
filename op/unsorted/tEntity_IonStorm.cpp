//	tEntity_IonStorm.cpp: tEntity_IonStorm, an ion storm entity.

#include "unsorted/tEntity.h"
#include "unsorted/tFx_IonStorm.h"

// HYPOTHESIS: the destructor (0x004127e4) goes straight to tEntity's (0x0040ffc9), so the base
// is tEntity, or a class between them with an inline destructor.
class tEntity_IonStorm : public tEntity
{
public:
	virtual ~tEntity_IonStorm();
	virtual void vfunction3();

	tFx_IonStorm *field_0x88;
};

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
