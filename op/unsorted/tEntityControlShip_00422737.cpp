//	Free and unattributed functions of the 4 KB page at 0x00422000 whose unit is not known.
// Unit:      unsorted/tEntityControlShip_00422737.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include <stdlib.h>

#include "unsorted/tEntityControlShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tTestEntity.h"
#include "unsorted/fn_004232aa_List.h"

extern tEntityMgr gEntityMgr_008e1060;

// HYPOTHESIS: reports to the ship when one of its two test points meets something, then carries
// out the first entry of the list, or keeps the heading when there is none.
// HYPOTHESIS: 0x005915ee returns the ship's fScriptNotify; the table names that shared body
// after tListBox_Base, hence the cast.
// FUNCTION: STARFLEETOP 0x00422737
void tEntityControlShip::fn_00422737()
{
	((fn_004232aa_List *)&m_50)->fn_00423384();
	tObject_0042310b_entry *entry = m_50.m_00;
	tEntityShip *ship = (tEntityShip *)m_04;
	int notify = ((tListBox_Base *)ship)->tListBox_Base::vfunction45();
	if (notify & 8)
	{
		tTestEntity test;
		float distance = ship->field_924;
		test.fRadius = (float)abs((int)distance);
		test.fn_0041089e(&ship->field_918);
		iTruth hit = gEntityMgr_008e1060.mDetectCollision(&test, m_04, kTrue);
		if ((distance >= 0.0 && hit == kTrue) || (distance < 0.0 && hit == kFalse))
			ship->fn_004102d9(8, hit, 0, 0, 0);
	}
	if (notify & 0x10)
	{
		tTestEntity test;
		test.fRadius = 20.0f;
		test.fn_0041089e(&ship->field_90c);
		if (gEntityMgr_008e1060.mDetectCollision(&test, m_04, kTrue))
			ship->fn_004102d9(0x10, 0, 0, 0, 0);
	}
	if (entry != 0)
	{
		if (fn_00422939(entry))
		{
			((fn_004232aa_List *)&m_50)->fn_004232aa((int *)entry);
			entry = m_50.m_00;
			if (entry == 0)
				return;
		}
		switch (entry->m_00)
		{
		case 3:
			if (entry->m_20)
				fn_00421ea9(entry);
			break;
		case 2:
			if (entry->m_20)
				fn_004220d5(entry);
			break;
		case 1:
			if (entry->m_20)
				fn_00421e76(entry);
			break;
		case 0:
			if (entry->m_20)
				fn_004221f5(entry);
			break;
		}
	}
	else
		fn_00422214();
}
