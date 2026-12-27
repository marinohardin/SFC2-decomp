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
#ifdef fn_00685000_cpp	// MATCH-ONLY: throw() for 0x00685320: the original has no unwind state around the call
	tSpriteCntl() throw();
#else
	tSpriteCntl();
#endif
	virtual ~tSpriteCntl();
	// HYPOTHESIS: a member of this class (the destructor calls it on itself first).
	void fn_006861a0();
#ifdef tSpriteCntl_stream	// MATCH-ONLY: one more member here changes the code of 0x0048eb9f
	// tPushBtnAsset's stream writer (0x00679760) ends with it and returns what it returns.
	class tStream& fn_006852e0( class tStream& s );
	// HYPOTHESIS: its stream reader (0x00679820) ends with this one in the same way.
	class tStream& fn_006852a0( class tStream& s );
#endif
	// t2DMapControl::vfunction42 (0x004ce6bf) calls 0x00685fc0 on its tSpriteCntl at +0x114
	// with the control; tVariableBtn::vfunction48 (0x004d519f) calls 0x004c99f4, 0x006860f0 and
	// 0x00685fc0 in turn on its member at +0x144, passing another button's member at +0x11c to the
	// first and itself to the other two.
	// HYPOTHESIS: 0x004c99f4 is a member of this class (it lies outside the class's range) and
	// copies the flag bits at +0x4 from the other object; the argument types.
	tSpriteCntl *fn_004c99f4( tSpriteCntl *other );
	void fn_006860f0( class tControl *control );
	void fn_00685fc0( class tControl *control );

	// HYPOTHESIS: two flag bits; 0x004c99f4 copies them one at a time.
	unsigned char field_04_0 : 1;
	unsigned char field_04_1 : 1;
	// HYPOTHESIS: vectors of pointers, from the folded destructor 0x00571a7a.
#ifdef tSpriteCntl_stream	// MATCH-ONLY: ~tPushBtnAsset expands the library vector's destructor
	std::vector<void*> field_08;
	std::vector<void*> field_18;
	std::vector<void*> field_28;
#else
	fn_005717f7_vector field_08;
	fn_005717f7_vector field_18;
	fn_005717f7_vector field_28;
#endif
};

#endif	// tSpriteCntl_h
