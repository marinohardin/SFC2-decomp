// Unit:      unsorted/tFx_Plasma.cpp
// Functions: 0x00501bd3 to 0x00502326, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"
#include "unsorted/tFx_Base.h"

extern double g_0090bef0;

// FUNCTION: STARFLEETOP 0x00501c2e
void tFx_Plasma::vfunction11()
{
	field_40 = false;
}

// FUNCTION: STARFLEETOP 0x00501c33
bool tFx_Plasma::vfunction9()
{
	return field_40;
}

// FUNCTION: STARFLEETOP 0x00501c37
// FUNCTION: STARFLEETOP 0x00501c53
tFx_Plasma::~tFx_Plasma()
{
}

// HYPOTHESIS: a moving point of the plasma effect; the original class is not known. It holds a
// start point, a velocity and the time it was launched.
class fn_00501dcd_Object
{
public:
	tPoint3 fn_00501dcd() const;

	tPoint3		m_00;
	tPoint3		m_0c;
	double		m_18;
};

// FUNCTION: STARFLEETOP 0x00501dcd
tPoint3 fn_00501dcd_Object::fn_00501dcd() const
{
	// MATCH-ONLY: the subtraction in two steps keeps the original's instruction order.
	double t = g_0090bef0;
	t -= m_18;
	return m_00 + m_0c * (float) t;
}
