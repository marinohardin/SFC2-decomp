//	tFx_Mauler.h
//
//	tFx_Mauler, an effect. Name from the exe's RTTI (base tFx_Base), vftable 0x007aa6b4.
//
#if !defined( tFx_Mauler_h )
#define tFx_Mauler_h

#include "unsorted/tFx_Base.h"

// 0x3c bytes (the factory 0x004fd339 allocates that much); the constructor is 0x004fcc33, slot 1
// 0x004fd2d0. Slot 11 (0x00508131) is shared with tFx_ESGLance: it stores its points at +0x20 and
// +0x2c and its value at +0x38. The class has no destructor of its own.
class tFx_Mauler : public tFx_Base
{
public:
	tFx_Mauler();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;
	void	fn_004fcc90(class tView3D *view);
};

typedef char tFx_Mauler_size_is_0x3c[ sizeof( tFx_Mauler ) == 0x3c ? 1 : -1 ];

#endif
