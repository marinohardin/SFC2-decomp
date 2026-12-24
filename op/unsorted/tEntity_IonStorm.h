//	tEntity_IonStorm.h: tEntity_IonStorm, an ion storm entity.
#ifndef tEntity_IonStorm_h
#define tEntity_IonStorm_h 1

#include "unsorted/tEntity.h"

class tFx_IonStorm;

// HYPOTHESIS: the destructor (0x004127e4) goes straight to tEntity's (0x0040ffc9), so the base
// is tEntity, or a class between them with an inline destructor.
class tEntity_IonStorm : public tEntity
{
public:
	tEntity_IonStorm();	// 0x0041274d
	virtual ~tEntity_IonStorm();
	virtual void vfunction3();

	tFx_IonStorm *field_0x88;
};

#endif
