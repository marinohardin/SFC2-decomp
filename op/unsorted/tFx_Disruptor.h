//	tFx_Disruptor.h: tFx_Disruptor, a 0x40-byte effect.
// Evidence:  class name and base tFx_Base from the exe's RTTI (.?AVtFx_Disruptor@@), vftable 0x007a9930; original file unknown

#ifndef tFx_Disruptor_h
#define tFx_Disruptor_h 1

#include "unsorted/tFx_Base.h"

// The factory 0x004ee92f allocates 0x40 bytes and calls the constructor 0x004ee046, which takes
// no argument: it builds the tFx_Base base, stores vftable 0x007a9930 and sets base members.
// The vftable overrides slots 1, 2, 9, 11 and 12 (0x004ee0aa, 0x004ee864, 0x005040b3, 0x004ef15b,
// 0x004f6ea7); the destructor 0x004ee0c6 stores it and calls tFx_Base's. Slot 12 stores its two
// points at +0x20 and +0x2c and its value at +0x38 and copies the first point to the base's
// field_14; slot 11 clears the byte at +0x3c that slot 9 returns.
class tFx_Disruptor : public tFx_Base
{
public:
	tFx_Disruptor();
	virtual ~tFx_Disruptor();
	virtual void vfunction2(void *a);
	virtual bool vfunction9();
	virtual void vfunction11();
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	tPoint3		field_20;
	tPoint3		field_2c;
	float		field_38;
	bool		field_3c;	// HYPOTHESIS: the type (slot 9 returns it as the base slot's bool)
};

typedef char tFx_Disruptor_size_is_0x40[sizeof(tFx_Disruptor) == 0x40 ? 1 : -1];

#endif
