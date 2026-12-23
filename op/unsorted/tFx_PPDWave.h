//	tFx_PPDWave.h: tFx_PPDWave, a wave of a PPD shot.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aa9b4; original file unknown)

#ifndef tFx_PPDWave_h
#define tFx_PPDWave_h 1

#include "unsorted/tFx_Base.h"

class tView3D;

// 0x48 bytes (the factory 0x005032f7 allocates that much); the constructor is 0x00502b35. The
// vftable overrides slots 1 and 11 (0x00502c54, 0x00502b9c) and adds slot 15 (0x00502eb6); slot 0
// is the deleting destructor the effects without a destructor of their own share (0x004ed97d).
// Slot 11 stores its points at +0x24 and +0x30 and its value at +0x3c, made positive with the
// sign kept at +0x44.
class tFx_PPDWave : public tFx_Base
{
public:
	tFx_PPDWave();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	virtual void vfunction16(tView3D *view, float length);	// slot 1 passes the view and the distance between the points

	float	field_20;	// HYPOTHESIS: the meaning (0x00502b35 stores the float at 0x0092f61c)
	tPoint3	field_24;
	tPoint3	field_30;
	float	field_3c;
	float	field_40;	// slot 1 stores a value made from field_3c and a random number
	char	field_44;	// HYPOTHESIS: the type (a byte store of 1 in 0x00502b35; slot 11 stores 0 or 1)
};

typedef char tFx_PPDWave_size_is_0x48[sizeof(tFx_PPDWave) == 0x48 ? 1 : -1];

#endif	// tFx_PPDWave_h
