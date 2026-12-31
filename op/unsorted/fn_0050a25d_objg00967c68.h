//	fn_0050a25d_objg00967c68.h: the class of the global object at 0x00967c68, the star dust drawn
//	around the camera. Shared by its unit (unsorted/fn_00509ED1.cpp) and its caller's.
// Evidence:  0x00509ed1 and 0x00509f99 (original file unknown)

#if !defined( fn_0050a25d_objg00967c68_h )
#define fn_0050a25d_objg00967c68_h

#include "Tiger/tvectormath.h"

class tView3D;

// HYPOTHESIS: the owner is unknown; the layout is from the two members.
class fn_0050a25d_objg00967c68
{
public:
	fn_0050a25d_objg00967c68();
	void fn_00509ed1(tView3D *view);
	void fn_00509f99(tView3D *view);

	tPoint3 field_0[350];	// the dust specks, in world coordinates
	bool field_1068;	// set once the specks are placed
};

#endif // fn_0050a25d_objg00967c68_h
