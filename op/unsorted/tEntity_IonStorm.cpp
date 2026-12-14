//	tEntity_IonStorm.cpp: tEntity_IonStorm, an ion storm entity.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the effect object the entity keeps is the exe's tFx_IonStorm; only the slots up
// to the last one called (offset 0x2c) are declared, and its base, tFx_Base, is left out because it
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
	virtual void vfunction11();
	// HYPOTHESIS: slot 11 (offset 0x2c) takes two points by reference and a float; the names and
	// meanings are not known.
	virtual void vfunction12(const tPoint3 &aPos, const tPoint3 &aPos2, float aValue);
};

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
