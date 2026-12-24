// Unit:      unsorted/fn_00412831.cpp
// Functions: 0x00412831 to 0x00412831, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity_IonStorm.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: the types of the two arguments, a point and the entity's ID.
// FUNCTION: STARFLEETOP 0x00412831
void fn_00412831(tPoint3 *aPos, tID aID)
{
	tEntity_IonStorm *storm = new tEntity_IonStorm;
	if (storm)
	{
		storm->fID = aID;
		storm->fn_0041089e(aPos);
		g_008e1060.mAddEntity(storm);
	}
}
