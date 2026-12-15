//	tFx_Transporter.h: tFx_Transporter, the effect a transporter entity keeps.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aac9c; original file unknown)

#ifndef tFx_Transporter_h
#define tFx_Transporter_h 1

#include "unsorted/tFx_Base.h"

// The vftable overrides slots 1 and 11 (0x00507fab, 0x00507a26) and adds slot 15 (0x00507aea);
// slot 0 is the deleting destructor the effects without a destructor of their own share
// (0x004ed97d). Slot 11 stores its points at +0x988 and +0x994, their distance at +0x9a0 and its
// value at +0x9a4, the last member: 0x9a8 bytes, RTTI's estimate (2472). tEntity_Transporter's
// destructor releases it through slot 9 (vfunction10).
class tFx_Transporter : public tFx_Base
{
public:
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	virtual void vfunction16();	// HYPOTHESIS: the signature

	char	pad_20[0x988 - 0x20];
	tPoint3	field_988;
	tPoint3	field_994;
	float	field_9a0;
	float	field_9a4;
};

typedef char tFx_Transporter_size_is_0x9a8[sizeof(tFx_Transporter) == 0x9a8 ? 1 : -1];

#endif	// tFx_Transporter_h
