//	tFx_Probe.h: tFx_Probe, a probe's effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aaaa4; original file unknown)

#ifndef tFx_Probe_h
#define tFx_Probe_h 1

#include "unsorted/tFx_Base.h"
#include "unsorted/tProbeHead.h"

// 0x84 bytes (0x00504339 allocates that much). The constructor 0x0050408d calls tFx_Base's,
// builds the head at +0x40 with the effect as its owner (0x00503fed), clears the list at +0x80
// and sets the byte at +0x3c; the destructor 0x00504110 returns each cell of that list (linked
// through +0x34) to the free list (0x00503fd6). The vftable overrides slots 1 and 12 (0x0050413e,
// 0x00504206) and shares slots 8 and 10 with tFx_Disruptor (0x005040b3, 0x004ef15b) and slot 11
// with tFx_Drone (0x005040b7), so its members up to +0x3c are tFx_Disruptor's. Slot 1 draws each
// cell of the list and, while +0x3c is set, the head.
class tFx_Probe : public tFx_Base
{
public:
	tFx_Probe();
	virtual ~tFx_Probe();
	virtual void vfunction2(void *a);
	virtual bool vfunction9();
	virtual void vfunction11();
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	virtual void vfunction13();

	tPoint3		field_20;
	tPoint3		field_2c;
	float		field_38;
	bool		field_3c;
	tProbeHead	field_40;
	void		*field_80;	// HYPOTHESIS: the type (the first 0x54-byte cell of the list)
};

typedef char tFx_Probe_size_is_0x84[sizeof(tFx_Probe) == 0x84 ? 1 : -1];

#endif	// tFx_Probe_h
