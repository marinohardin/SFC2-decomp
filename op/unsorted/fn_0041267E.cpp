// Unit:      unsorted/fn_0041267E.cpp
// Functions: 0x0041267e to 0x0041267e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Tiger/tvectormath.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntity_DustCloud.h"

void fn_004bd431();

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0041267e
void fn_0041267e(tPoint3 *aPos, tID aID)
{
	tEntity_DustCloud *cloud = new tEntity_DustCloud;
	if (cloud)
	{
		cloud->fID = aID;
		cloud->fn_0041089e(aPos);
		g_008e1060.mAddEntity(cloud);
	}
}

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004126f2
void fn_004126f2()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008e0a28; its name is not known.
// FUNCTION: STARFLEETOP 0x00412703
tMatrix g_008e0a28;
