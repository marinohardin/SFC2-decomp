//	tEntity_IonStorm.cpp: tEntity_IonStorm, an ion storm entity.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the effect object the entity keeps is the exe's tFx_IonStorm; only the slots up
// to the one called (offset 0x24) are declared, and its base, tFx_Base, is left out because it
// is declared only inside another unit.
class tFx_IonStorm
{
public:
	virtual ~tFx_IonStorm();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
};

// HYPOTHESIS: the destructor (0x004127e4) goes straight to tEntity's (0x0040ffc9), so the base
// is tEntity, or a class between them with an inline destructor.
class tEntity_IonStorm : public tEntity
{
public:
	virtual ~tEntity_IonStorm();

	tFx_IonStorm *field_0x88;
};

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
