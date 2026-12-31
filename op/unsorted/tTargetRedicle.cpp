// Unit:      unsorted/tTargetRedicle.cpp
// Functions: 0x004bcaa7 to 0x004bcaa7, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tTargetRedicle.h"
float frand();

extern float g_0085366c;
extern float g_00853670;
extern float g_00853674;
extern int g_0091a234;

// HYPOTHESIS: a global tMatrix at 0x0091a1e8; its name is not known.
// FUNCTION: STARFLEETOP 0x004bca84
// FUNCTION: STARFLEETOP 0x004bca95
tMatrix g_0091a1e8;

// HYPOTHESIS: a flicker intensity, redrawn once per value of g_0085366c.
// FUNCTION: STARFLEETOP 0x004bcaa7
float tTargetRedicle::fn_004bcaa7()
{
	float result;
	if( g_0091a234 == 0 )
	{
		result = 1.0f;
	}
	else
	{
		if( g_00853670 != g_0085366c )
		{
			g_00853674 = frand() * ( 6 - g_0091a234 );
			if( g_00853674 > 1.0f )
				g_00853674 = 1.0f;
			else if( g_00853674 < 0.0f )
				g_00853674 = 0.0f;
		}
		result = g_00853674;
	}
	g_00853670 = g_0085366c;
	return result;
}
