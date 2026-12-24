#ifndef tFx_MaulerMuzzleFlash_h
#define tFx_MaulerMuzzleFlash_h

#include "unsorted/tFx_Base.h"
#include "unsorted/tApp3dBase.h"

// Slot 2 reads the members after the base; tFx_DisruptorMuzzleFlash has the same layout.
class tFx_MaulerMuzzleFlash : public tFx_Base
{
public:
	tFx_MaulerMuzzleFlash(float duration);
	virtual ~tFx_MaulerMuzzleFlash();
	virtual void vfunction2(void *a);

	tPoint3		field_20;
	float		field_2c;	// HYPOTHESIS: the type (no matched function reads it)
	float		field_30;	// HYPOTHESIS: the flash's duration (slot 2 divides the elapsed time by it)
	float		field_34;	// HYPOTHESIS: the start time (slot 2 subtracts it from the global at 0x0092f61c)
	bool		field_38;	// HYPOTHESIS: the type (slot 2 draws only when it is set)
};

#endif
