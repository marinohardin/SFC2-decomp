//	tFx_HeavyDisruptor.h
//
//	tFx_HeavyDisruptor, an effect. Name from the exe's RTTI (base tFx_Base), vftable 0x007aa388.
//
#if !defined( tFx_HeavyDisruptor_h )
#define tFx_HeavyDisruptor_h

#include "unsorted/tFx_Base.h"

class tView3D;

// 0x3c bytes (the factory 0x004f5490 allocates that much); the constructor is 0x004f4d5a, slot 1
// 0x004f5427. Slot 11 (0x00508131) is shared with tFx_ESGLance: it stores its points at +0x20 and
// +0x2c and its value at +0x38. The class has no destructor of its own.
class tFx_HeavyDisruptor : public tFx_Base
{
public:
	tFx_HeavyDisruptor();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;
	void	fn_004f4db7(tView3D *view);
};

typedef char tFx_HeavyDisruptor_size_is_0x3c[ sizeof( tFx_HeavyDisruptor ) == 0x3c ? 1 : -1 ];

#endif
