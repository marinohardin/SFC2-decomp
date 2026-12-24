// Unit:      unsorted/fn_00412000.cpp
// Functions: 0x00412146 to 0x00412146, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

extern int g_00c7c140;	// HYPOTHESIS: the frame number
extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern int g_0083c314;
extern tPoint2 g_008e09c0[4];

// HYPOTHESIS: the four corners of a square of half-size 0.15, turned by the clock.
// FUNCTION: STARFLEETOP 0x00412146
tPoint2* fn_00412146()
{
	if (g_00c7c140 != g_0083c314)
	{
		// MATCH-ONLY: one tPoint3 for the three temporaries; it gives the original's stack slots.
		tPoint3 v;
		v.y = g_00c7c150 * 682.0;
		// HYPOTHESIS: adding 1.5 * 2^23 leaves the rounded integer in the float's low bits.
		v.y += 12582912.0f;
		tAngle angle = *(int*)&v.y;
		g_0083c314 = g_00c7c140;

		v.z = Sine(angle);
		v.y = Cosine(angle);
		float c = v.y * 0.15f;
		v.y = -c;
		v.x = v.z * 0.15f;

		g_008e09c0[0].x = v.y - v.x;
		g_008e09c0[0].y = (v.z = -v.x) + c;
		g_008e09c0[1].x = c - v.x;
		g_008e09c0[1].y = v.x + c;
		g_008e09c0[2].x = c - v.z;
		g_008e09c0[2].y = v.x + v.y;
		g_008e09c0[3].x = v.y - v.z;
		g_008e09c0[3].y = v.z + v.y;
	}
	return g_008e09c0;
}
