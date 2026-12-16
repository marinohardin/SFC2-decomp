//	tFx_DisruptorMuzzleFlash.h: tFx_DisruptorMuzzleFlash, the flash of a disruptor shot.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007a9974; original file unknown)

#ifndef tFx_DisruptorMuzzleFlash_h
#define tFx_DisruptorMuzzleFlash_h 1

#include "unsorted/tFx_Base.h"

class tBmpSurf;

// 0x3c bytes (the factory 0x004eecb7 allocates that much). The constructor 0x004ee996 calls
// tFx_Base's, sets the vftable, stores its argument at +0x30 and the global at 0x0092f61c at
// +0x34, sets the base's field_10 to 1.5 and loads its texture (the name at 0x0085781c) once. The vftable overrides slots 1, 2, 9, 11 and 12 (0x004eea06, 0x004eea2d, 0x004fd8e3,
// 0x004eea01, 0x004f3c55); the destructor 0x004eea22 stores it and calls tFx_Base's. Slot 12 is
// one body with tFx_Corpses' slot 12: it stores the first point at +0x20 and the value at +0x2c.
// Slot 9 returns the byte at +0x38 and slot 11 clears it.
class tFx_DisruptorMuzzleFlash : public tFx_Base
{
public:
	tFx_DisruptorMuzzleFlash(tBmpSurf *bmp);	// HYPOTHESIS: the argument type, as tFx_Plasma's
	virtual ~tFx_DisruptorMuzzleFlash();
	virtual void vfunction2(void *a);
	virtual bool vfunction9();
	virtual void vfunction11();
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	tPoint3		field_20;
	float		field_2c;
	tBmpSurf	*field_30;	// HYPOTHESIS: the type (the constructor's argument)
	float		field_34;	// HYPOTHESIS: the type (copies the float global at 0x0092f61c)
	bool		field_38;	// HYPOTHESIS: the type (slot 9 returns it as the base slot's bool)
};

typedef char tFx_DisruptorMuzzleFlash_size_is_0x3c[sizeof(tFx_DisruptorMuzzleFlash) == 0x3c ? 1 : -1];

#endif	// tFx_DisruptorMuzzleFlash_h
