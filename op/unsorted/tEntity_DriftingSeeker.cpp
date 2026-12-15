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
