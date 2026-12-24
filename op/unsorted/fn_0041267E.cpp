// Unit:      unsorted/fn_0041267E.cpp
// Functions: 0x0041267e to 0x0041267e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntity_DustCloud.h"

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
