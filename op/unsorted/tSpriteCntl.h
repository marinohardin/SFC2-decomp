//	tSpriteCntl.h: tSpriteCntl.
// Evidence:  class (RTTI: tSpriteCntl type descriptor 0x00853db0, vtable 0x007a3084; original
// file unknown)

#ifndef tSpriteCntl_h
#define tSpriteCntl_h 1

#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: 0x00684bb0 is the constructor (the asset factory calls it on a fresh member).
class tSpriteCntl
{
public:
	tSpriteCntl();
	virtual ~tSpriteCntl();
	// HYPOTHESIS: a member of this class (the destructor calls it on itself first).
	void fn_006861a0();

	unsigned char field_04[ 0x8 - 0x4 ];
	// HYPOTHESIS: vectors of pointers, from the folded destructor 0x00571a7a.
	fn_005717f7_vector field_08;
	fn_005717f7_vector field_18;
	fn_005717f7_vector field_28;
};

#endif	// tSpriteCntl_h
