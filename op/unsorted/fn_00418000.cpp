// Unit:      unsorted/fn_00418000.cpp
// Functions: 0x004182a8 to 0x00418430, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Mine.h"
#include "unsorted/tEntity_Transporter.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tEngineeringOfficerSystem.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004182a8
bool tEngineeringOfficerSystem::fn_004182a8()
{
	if (field_b0 > 0)
	{
		field_b4.vfunction3((float)--field_b0);
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004182dd
void tEntityShip::fn_004182dd(int aType, tID aMineID, tPoint3 aPoint, int param_4)
{
	tEntity_Transporter *transporter = new tEntity_Transporter(fn_00754a9b(), aPoint);
	if (transporter)
	{
		static tObject_0040ce21 marker("Transporting plastic explosives!");
		transporter->fID = g_008e1060.mGetNextPlayerID();
		transporter->fn_0041089e(&fCurrPos);
		g_008e1060.mAddEntity(transporter);
	}
	tEntity_Mine *mine = new tEntity_Mine;
	if (mine)
	{
		static tObject_0040ce21 marker("Mining!");
		mine->fID = aMineID;
		mine->fn_0041089e(&aPoint);
		mine->fn_00412981(fID);
		mine->fn_00412999(aType);
		mine->fn_004129e2();
		g_008e1060.mAddEntity(mine);
	}
}
