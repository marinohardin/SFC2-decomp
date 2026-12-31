//	g_0096e418_Entry.h: fn_0051863f_Holder, one shield's entry of the table at 0x0096e418.

#ifndef g_0096e418_Entry_h
#define g_0096e418_Entry_h 1

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the table at 0x0096e41c from its real start, 4 bytes earlier: each entry opens with
// the two angles that bound a shield; g_0096e41c_Entry sees them as the end of the entry before.
// The class is named after its constructor, 0x0051863f.
struct fn_0051863f_Holder
{
	tAngle m_00[2];
	long m4;
	float m8;
	fn_0051863f_Holder(long a, float b, float c);
};
extern fn_0051863f_Holder g_0096e418[6];

#endif	// g_0096e418_Entry_h
