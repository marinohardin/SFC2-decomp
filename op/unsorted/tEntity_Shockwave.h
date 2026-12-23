//	tEntity_Shockwave.h: tEntity_Shockwave, a shockwave entity.
// Evidence:  class (RTTI: base tEntity, vftable 0x00797c2c; original file unknown)

#ifndef tEntity_Shockwave_h
#define tEntity_Shockwave_h 1

#include "unsorted/tEntity.h"

class tFx_Base;

// The vftable overrides slots 0, 2, 10, 13, 17 and 21 (0x00420ab4, 0x00420b81, 0x00420b1d,
// 0x00421671, 0x00420ab0, 0x00420d52) and shares slot 20 with tEntity_ESG (0x0042167b, a
// constant count). Slot 21 fills the record with the entity's position and a strength that
// falls off with the time since the double at +0x88.
class tEntity_Shockwave : public tEntity
{
public:
	tEntity_Shockwave();	// body at 0x00420a26
	virtual ~tEntity_Shockwave();
	virtual void vfunction3();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual float vfunction14();
	virtual int vfunction18();
	virtual int vfunction21();
	virtual void vfunction22(unsigned aIndex, void *aRecord);

	double	field_0x88;	// HYPOTHESIS: the time the shockwave started
	tFx_Base	*field_0x90;	// HYPOTHESIS: the type (the destructor calls slot 10 through it)
	float	field_0x94;	// HYPOTHESIS: the factor vfunction14 applies to fRadius
};

// HYPOTHESIS: RTTI's estimate (152 bytes).
typedef char tEntity_Shockwave_size_is_0x98[sizeof(tEntity_Shockwave) == 0x98 ? 1 : -1];

#endif	// tEntity_Shockwave_h
