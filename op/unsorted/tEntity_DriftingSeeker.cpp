//	tEntity_DriftingSeeker.cpp: tEntity_DriftingSeeker, the drifting seeker entity.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tEntity_Seeker.h"

// FUNCTION: STARFLEETOP 0x00420572
tEntity_DriftingSeeker::tEntity_DriftingSeeker()
{
	// HYPOTHESIS: a classification flag, bit 13; its meaning is not known.
	fClassification |= 0x2000;
}

// FUNCTION: STARFLEETOP 0x00420588
int tEntity_DriftingSeeker::vfunction18()
{
	return 0xe;
}

extern double g_0090bef0;
// HYPOTHESIS: a named constant (0.05) defined elsewhere; a literal divisor is folded into a
// multiply, while the original divides by the stored value (0x004205ad).
extern const double g_00797410;

// FUNCTION: STARFLEETOP 0x004205ad
void tEntity_DriftingSeeker::vfunction72()
{
	double elapsed = g_0090bef0 - field_0x1e0;
	if (elapsed < g_00797410)
	{
		float scale = (float)(1.0 - elapsed / g_00797410);
		tMatrix m;
		m.mIdentity();
		int z = (int)(scale * field_0x288);
		int y = (int)(scale * field_0x28c);
		if (z < 0)
			z += 0x2000;
		if (y < 0)
			y += 0x2000;
		m.mRotZ(z);
		m.mRotY(y);
		// The direction, archived as "fDirection" by tEntity_Seeker's slot 10.
		m.mTransform(*(tPoint3 *)&field_0x248[0]);
	}
}
