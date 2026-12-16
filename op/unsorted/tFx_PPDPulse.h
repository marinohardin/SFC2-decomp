//	tFx_PPDPulse.h: tFx_PPDPulse, a pulse of a PPD shot.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aa9fc; original file unknown)

#ifndef tFx_PPDPulse_h
#define tFx_PPDPulse_h 1

#include "unsorted/tFx_Base.h"

// 0x48 bytes (the factory 0x00503dac allocates that much); the constructor is 0x00503474. The
// vftable overrides slots 1 and 11 (0x00503570, 0x005034d8) and adds slots 15 and 16 (0x005037c4,
// 0x00503ad5); slot 0 is the deleting destructor the effects without a destructor of their own
// share (0x004ed97d). Slot 11 stores its points at +0x28 and +0x34 and its value at +0x40.
class tFx_PPDPulse : public tFx_Base
{
public:
	tFx_PPDPulse();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	virtual void vfunction16();	// HYPOTHESIS: the signature
	virtual void vfunction17();	// HYPOTHESIS: the signature

	double	field_20;	// HYPOTHESIS: a time (the constructor stores the clock at 0x0090bef0 here)
	tPoint3	field_28;
	tPoint3	field_34;
	float	field_40;
	long	field_44;	// HYPOTHESIS: the type
};

typedef char tFx_PPDPulse_size_is_0x48[sizeof(tFx_PPDPulse) == 0x48 ? 1 : -1];

#endif	// tFx_PPDPulse_h
