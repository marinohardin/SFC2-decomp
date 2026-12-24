//	tFx_HeavyPhoton.h: tFx_HeavyPhoton, a heavy photon torpedo's effect.
// Evidence:  class (RTTI name; original file unknown)

#ifndef tFx_HeavyPhoton_h
#define tFx_HeavyPhoton_h 1

#include "unsorted/tFx_Base.h"

class tObject_00413ac3_arg;

// HYPOTHESIS: an element laid out as fn_005008f4_element, drawn the same way.
class fn_004f6213_element
{
public:
	fn_004f6213_element();
	void fn_004f6213( tObject_00413ac3_arg *renderer, tPoint3 pos );
	char m00[0x18];
};

// Slot 2 (0x004f63e3) reads the point at +0x20, the flag at +0x3c and the 16 elements at +0x40.
// HYPOTHESIS: the size (the factory 0x004f66d9 allocates 0x1c0 bytes) and the members between,
// which are tFx_Photon's: its slot 2 does the same.
class tFx_HeavyPhoton : public tFx_Base
{
public:
	tFx_HeavyPhoton();
	virtual ~tFx_HeavyPhoton();
	virtual void vfunction2(void *a);

	tPoint3	field_20;	// the position slot 2 draws at
	tPoint3	field_2c;
	float	field_38;
	bool	field_3c;	// HYPOTHESIS: the type
	char	pad_3d[3];
	fn_004f6213_element	field_40[16];
};

typedef char tFx_HeavyPhoton_size_is_0x1c0[sizeof(tFx_HeavyPhoton) == 0x1c0 ? 1 : -1];

#endif	// tFx_HeavyPhoton_h
