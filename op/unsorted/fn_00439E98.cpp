// Unit:      unsorted/fn_00439E98.cpp
// Profile:   game-release (harness/units.json)

#include "unsorted/tProbeSystem.h"
// The class is in unsorted/tProbeSystem.h; empty lines keep the line numbers.
















// FUNCTION: STARFLEETOP 0x00439ff6
float tProbeSystem::vfunction72()
{
	if (m_9c > 0)
	{
		if (m_80 == 0)
		{
			if (fn_b8() < 1.0f)
				return 1.0f;
		}
		else
		{
			if (m_b8 < 1.0f)
				return 2.0f;
		}
	}
	return 0.0f;
}
