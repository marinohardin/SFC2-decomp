//	tFx_NatExplosion.h
//
//	tFx_NatExplosion, an effect. Name from the exe's RTTI (base tFx_Base), vftable 0x007aa7ac.
//
#if !defined( tFx_NatExplosion_h )
#define tFx_NatExplosion_h

#include "unsorted/tFx_Base.h"

// 0x30 bytes (the factory 0x004feff3 allocates that much); the constructor is 0x004fed50, slot 1
// 0x004fef80. Slot 11 (0x004f3c55) is shared with tFx_Corpses and tFx_Shockwave2: it stores the
// point at +0x20 and the value at +0x2c. The class has no destructor of its own.
class tFx_NatExplosion : public tFx_Base
{
public:
	tFx_NatExplosion();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	void fn_004fed98(class tView3D *view);	// HYPOTHESIS: the return type (slot 1 ignores it)

	tPoint3	field_20;
	float	field_2c;
};

typedef char tFx_NatExplosion_size_is_0x30[ sizeof( tFx_NatExplosion ) == 0x30 ? 1 : -1 ];

#endif
