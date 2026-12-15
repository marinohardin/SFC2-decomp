//	tFx_Pulsar.h: tFx_Pulsar, a pulsar's effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aab40; original file unknown)

#ifndef tFx_Pulsar_h
#define tFx_Pulsar_h 1

#include "unsorted/tFx_Base.h"

// 0x30 bytes (the factory 0x005053ec allocates that much); the constructor is 0x00505133. The
// vftable overrides slots 1 and 13 (0x00505182, 0x0050517b) and shares slot 11 with tFx_Corpses
// (0x004f3c55: the point at +0x20, the value at +0x2c); slot 0 is the deleting destructor the
// effects without a destructor of their own share (0x004ed97d).
class tFx_Pulsar : public tFx_Base
{
public:
	tFx_Pulsar();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	virtual float vfunction14();

	tPoint3	field_20;
	float	field_2c;
};

typedef char tFx_Pulsar_size_is_0x30[sizeof(tFx_Pulsar) == 0x30 ? 1 : -1];

#endif	// tFx_Pulsar_h
