//	g_0096e418_Entry.h: g_0096e418_Entry, one shield's entry of the table at 0x0096e418.

#ifndef g_0096e418_Entry_h
#define g_0096e418_Entry_h 1

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the table at 0x0096e41c from its real start, 4 bytes earlier: each entry opens with
// the two angles that bound a shield; g_0096e41c_Entry sees them as the end of the entry before.
struct g_0096e418_Entry
{
	tAngle m_00[2];
	int m_04;
	float m_08;
};
extern g_0096e418_Entry g_0096e418[6];

#endif	// g_0096e418_Entry_h
