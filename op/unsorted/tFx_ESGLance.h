//	tFx_ESGLance.h: tFx_ESGLance, the effect of an ESG lance.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aa1c4; original file unknown)

#ifndef tFx_ESGLance_h
#define tFx_ESGLance_h 1

#include "unsorted/tFx_Base.h"

class tView3D;

// The constructor is 0x004f242a. The vftable overrides slots 1 and 11 (0x004f28e3, 0x00508131);
// slot 0 is the deleting destructor the effects without a destructor of their own share
// (0x004ed97d). Slot 11, which tFx_Phaser and tFx_TRBeam share, stores its points at +0x20 and
// +0x2c and its value at +0x38.
class tFx_ESGLance : public tFx_Base
{
public:
	tFx_ESGLance();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	void fn_004f248a();	// HYPOTHESIS: the class (between the constructor and 0x004f24df; 0x004f250b ends with it) and the return type
	float fn_004f24df(float a);	// HYPOTHESIS: the class (+0x38 of this, between its constructor and slot 2) and the types
	void fn_004f250b(tView3D *view);	// HYPOTHESIS: the return type (slot 2 ignores it)

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;
	long	field_3c;	// HYPOTHESIS: the type (the constructor stores an integer zero)
};

// HYPOTHESIS: RTTI's estimate (64 bytes); no allocation of the class has been read yet.
typedef char tFx_ESGLance_size_is_0x40[sizeof(tFx_ESGLance) == 0x40 ? 1 : -1];

#endif	// tFx_ESGLance_h
