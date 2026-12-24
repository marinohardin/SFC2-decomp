// Unit:      unsorted/fn_004ADDAF.cpp
// Functions: 0x004addaf to 0x004ade17, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004addff_owner.h"
#include "unsorted/tState_Tactical.h"

// HYPOTHESIS: pi, as unsorted/tState_Namespace_Tactical__tCameraMgrEx.cpp declares it.
extern const double g_007a1398;

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004addaf
fn_004adde5_Object::fn_004adde5_Object()
{
	field_00 = 0.0f;
	field_04 = 0.0f;
	field_08 = g_007a1398 * 0.25;
	field_0c = field_08 * 4.0f;
	field_10 = 1.25f;
	field_14 = 0;
	field_18 = 0;
	field_1c = false;
}

// FUNCTION: STARFLEETOP 0x004adde5
void fn_004adde5_Object::fn_004adde5( int arg1 )
{
	if ( arg1 > 0 )
		field_14++;
	else if ( arg1 < 0 )
		field_14--;
	else
		field_14 = 0;
}

}	// namespace tState_Namespace_Tactical











// FUNCTION: STARFLEETOP 0x004addff
void fn_004addff_owner::fn_004addff(float a1, float a2, float a3)
{
	m_8 = a1;
	m_c = a2;
	m_10 = a3;
}

extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern float g_00c7c15c;	// HYPOTHESIS: the frame time step

#include "unsorted/fn_004ade17_owner.h"















// FUNCTION: STARFLEETOP 0x004ade17
float fn_004ade17_owner::fn_004ade17()
{
	if (m14 > 0)
		m14 = 1;
	else if (m14 < 0)
		m14 = -1;

	int dir = m14;
	if (dir != 0)
	{
		if (m18 != 0 && ((m18 ^ dir) & 0x80000000) == 0)
		{
			if (!m1c)
			{
				double now = g_00c7c150;
				float elapsed = now - m04;
				if (elapsed >= m10)
				{
					if (m00 < 0.0f)
						m00 = -m0c;
					else
						m00 = m0c;
					m1c = true;
				}
			}
		}
		else
		{
			double now = g_00c7c150;
			m04 = now;
			m00 = dir * m08;
			m1c = false;
		}
	}
	else if (m18 != 0)
	{
		m00 = 0.0f;
	}

	m14 = 0;
	m18 = dir;
	return g_00c7c15c * m00;
}
