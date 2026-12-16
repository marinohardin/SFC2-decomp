// Unit:      unsorted/fn_00439E98.cpp
// Profile:   game-release (harness/units.json)

#include "unsorted/tProbeSystem.h"
// The class is in unsorted/tProbeSystem.h; empty lines keep the line numbers.
















// FUNCTION: STARFLEETOP 0x00439ff6
float tProbeSystem::vfunction72()
{
	if (m_84.m18 > 0)
	{
		if (m_80 == 0)
		{
			if (fn_b8() < 1.0f)
				return 1.0f;
		}
		else
		{
			if (m_a0.m18 < 1.0f)
				return 2.0f;
		}
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x0043a03d
float tProbeSystem::vfunction76(float param_1, float param_2)
{
	if (m_84.m18 > 0)
	{
		if (m_80 == 0)
		{
			if (fn_b8() < 1.0f && 1.0f < param_1)
			{
				tMinMaxFloat* value = &m_a0;
				value->vfunction3(param_2 + value->m18);
				param_1 -= 1.0f;
			}
		}
		else
		{
			if (fn_b8() < 1.0f && 2.0f < param_1)
			{
				tMinMaxFloat* value = &m_a0;
				value->vfunction3(param_2 * 0.5f + value->m18);
				param_1 -= 2.0f;
			}
		}
	}
	return param_1;
}
