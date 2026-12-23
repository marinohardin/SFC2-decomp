//	tFx_Photon.h: tFx_Photon, a photon torpedo's effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aa8dc; original file unknown)

#ifndef tFx_Photon_h
#define tFx_Photon_h 1

#include "unsorted/tFx_Base.h"

class tObject_00413ac3_arg;

// HYPOTHESIS: no header declares the array element yet; a minimal form so the constructor can be written.
class fn_005008f4_element
{
public:
	fn_005008f4_element();
	void fn_00500976( tObject_00413ac3_arg *renderer, tPoint3 pos );
	char m00[0x18];
};

// 0x1c0 bytes. The vftable has a destructor of its own (0x005008cd, 0x005008e9: stores the
// vftable and calls tFx_Base's), overrides slot 1 (0x00500c30) and shares slots 8, 10 and 11
// with tFx_Disruptor (0x005040b3, 0x004ef15b, 0x004f6ea7), so its members up to +0x3c are
// tFx_Disruptor's: two points at +0x20 and +0x2c, a value at +0x38 and the flag at +0x3c.
class tFx_Photon : public tFx_Base
{
public:
	tFx_Photon();
	virtual ~tFx_Photon();
	virtual void vfunction2(void *a);
	virtual bool vfunction9();
	virtual void vfunction11();
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	tPoint3 field_20;	// the position slot 2 draws at
	tPoint3 field_2c;
	float field_38;
	char field_3c; char field_3d[3]; fn_005008f4_element field_40[16];
};
typedef char tFx_Photon_size_is_0x1c0[sizeof(tFx_Photon) == 0x1c0 ? 1 : -1];

#endif	// tFx_Photon_h
