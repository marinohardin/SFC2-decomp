// Unit:      unsorted/tFx_Plasma.cpp
// Functions: 0x00501bd3 to 0x00502326, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_spark_members
#include "Tiger/tvectormath.h"
#include "unsorted/tFx_Base.h"
#include <math.h>

extern double g_0090bef0;
extern float g_007aa93c;	// 2.0f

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

// FUNCTION: STARFLEETOP 0x00501dcd
tPoint3 fn_00501dcd_Object::fn_00501dcd() const
{
	// MATCH-ONLY: the subtraction in two steps keeps the original's instruction order.
	double t = g_0090bef0;
	t -= m_18;
	return m_00 + m_0c * (float) t;
}

// FUNCTION: STARFLEETOP 0x00502326
void tFx_Plasma::vfunction13()
{
	int count = 1;
	int i;

	field_14 = field_20;
	for (i = 0; i < 200; i++)
	{
		if (field_48[i].m_20)
		{
			field_14 += field_48[i].fn_00501dcd();
			count++;
		}
	}
	field_14 /= (float) count;

	field_10 = g_007aa93c;
	for (i = 0; i < 200; i++)
	{
		if (field_48[i].m_20)
		{
			tPoint3 d = field_48[i].fn_00501dcd() - field_14;
			float r = d * d;
			if (field_10 < r)
				field_10 = r;
		}
	}
	field_10 = (float) sqrt(field_10);
}
