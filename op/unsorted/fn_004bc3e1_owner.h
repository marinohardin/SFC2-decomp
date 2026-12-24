//	fn_004bc3e1_owner.h: the object at tState_Tactical's field_1ac, as its draw method sees it.
// Evidence:  0x004bc282 fills the object and 0x004bc3e1 draws it (original class unknown)

#ifndef fn_004bc3e1_owner_h
#define fn_004bc3e1_owner_h 1

#include "Tiger/tvectormath.h"
#include "unsorted/tGLRgbQuad.h"

// HYPOTHESIS: the list head at tState_Tactical's field_1ac.
class fn_004bc3e1_owner
{
public:
	void fn_004bc3e1( int *view );

	int			field_00;    // the number of points
	tPoint3		*field_04;    // their positions
	tGLRgbQuad	*field_08;    // their colours
};

#endif
