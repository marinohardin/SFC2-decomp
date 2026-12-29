// Unit:      unsorted/tAICalculation_0051DA47.cpp
// Functions: 0x0051da47 to 0x0051da47, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICalculation.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/fn_0045a7c2_Object.h"

// HYPOTHESIS: an empty class thrown when the calculation was told to stop; its name is unknown.
class fn_0051da47_Exception {};

// FUNCTION: STARFLEETOP 0x0051da47
void tAICalculation::fn_0051da47( void )
{
	if (field_0d == true)
		throw fn_0051da47_Exception();
	if (g_00c7c120.mGetTick() > field_18)
	{
		double start = g_00c7c120.mGetTick();
		fn_0045a7c2()->v44();
		double now = g_00c7c120.mGetTick();
		field_18 = (now - start) * field_10 + now;
	}
}
