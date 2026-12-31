//	tFx_Phaser.h: tFx_Phaser, a phaser beam's effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aa880; original file unknown)

#ifndef tFx_Phaser_h
#define tFx_Phaser_h 1

#include "unsorted/tFx_Base.h"

class tBmpSurf;

// HYPOTHESIS: the parameter type is the caller's (the constructor 0x004ffe06 copies 12 bytes
// from it to +0x40); members from 0x004ffe06 and 0x004ffe39, size 0x4c from the allocation in
// 0x0050037b. The vftable overrides slot 1 (0x00500312) and shares slot 11 with tFx_ESGLance
// (0x00508131: the points at +0x20 and +0x2c and the value at +0x38); slot 0 is the deleting
// destructor the effects without a destructor of their own share (0x004ed97d).
class tFx_Phaser : public tFx_Base
{
public:
	tFx_Phaser( tBmpSurf *bmp );
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	void fn_004ffe39(tView3D *view);	// 0x00500306 passes its own ecx and argument on
	void fn_00500306(tView3D *view);	// 0x00500312 calls it on itself with its view
	tPoint3	field_20;	tPoint3	field_2c;	float	field_38;	float	field_3c;	tPoint3	field_40;
};
typedef char tFx_Phaser_size_is_0x4c[sizeof(tFx_Phaser) == 0x4c ? 1 : -1];

#endif	// tFx_Phaser_h
