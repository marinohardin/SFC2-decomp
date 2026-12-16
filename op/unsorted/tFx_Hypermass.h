//	tFx_Hypermass.h: tFx_Hypermass, a hypermass's effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aa568; original file unknown)

#ifndef tFx_Hypermass_h
#define tFx_Hypermass_h 1

#include "unsorted/tFx_Base.h"

// 0x004f819c (unsorted/fn_004F819C.cpp): the constructor calls it.
void fn_004f819c();

// 0x3c bytes (the factory 0x004f851f allocates that much); the constructor is 0x004f81e2. The
// vftable overrides slots 1 and 11 (0x004f82c6, 0x004f823d); slot 0 is the deleting destructor
// the effects without a destructor of their own share (0x004ed97d). Slot 11 stores its points
// at +0x20 and +0x2c and its value at +0x38, then sets the base's field_14 and field_10.
class tFx_Hypermass : public tFx_Base
{
public:
	tFx_Hypermass();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;
};

typedef char tFx_Hypermass_size_is_0x3c[sizeof(tFx_Hypermass) == 0x3c ? 1 : -1];

#endif	// tFx_Hypermass_h
