// Unit:      unsorted/tFleetPanel_0048C52C.cpp
// Functions: 0x0048c52c to 0x0048c632, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFleetPanel.h"
#include "unsorted/fn_00426988_Class.h"
#include "unsorted/fn_00524f48_List.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tFleetEntry.h"

long fn_004d3564( const char* arg1, const char* arg2, int arg3 );
void fn_004d357b( long arg1, long arg2, long arg3 );

extern tEntityMgr g_008e1060;

// Hands the ships of the list that are in the team's fleet to the panel's six entries, and marks
// the player's own as the active one.
// HYPOTHESIS: the callers pass one list twice; the second is used as the team's record, whose
// first 0x10 bytes are the list. The casts of the entries: they are kept through the button
// interface (tFleetPanel.cpp), and 0x004c3581 is tFleetEntry's.
// FUNCTION: STARFLEETOP 0x0048c52c
void tFleetPanel::fn_0048c52c(std::vector<int> *pList1, std::vector<int> *pList2)
{
	for (int i = 0; i < 6; i++)
	{
		if (m_apButton[i])
			((tFleetEntry *)m_apButton[i])->fn_004c3581(0);
	}

	int count = 0;
	fn_00524f48_List *fleet = (fn_00524f48_List *)((fn_00426988_Class *)pList2)->fn_00426bcc();
	if (!fleet)
		return;

	int player = ((tObject_00525081 *)&g_008e1060)->fn_00525081();
	for (std::vector<int>::iterator it = pList1->begin(); it != pList1->end(); it++)
	{
		int id = *it;
		if (g_008e1060.fn_0042496f(id) && fleet->fn_00524f92(id))
		{
			if (id == player)
				fn_004d3564(m_psz04, "ActiveShip", count + 1);
			if (count < 6)
			{
				// The original calls the member on a null entry too.
				if (m_apButton[count])
					((tFleetEntry *)m_apButton[count])->fn_004c3581((int)g_008e1060.fn_0042496f(id));
				else
					((tFleetEntry *)m_apButton[count])->fn_004c3581(0);
			}
			count++;
		}
	}
	m_n50 = count;
	fn_004d357b((long)"A3_FLEET", (long)"ActiveShip", count);
	vfunction2();
}

// Gives each of the six entries the ID of the ship at the same place in the list.
// FUNCTION: STARFLEETOP 0x0048c632
void tFleetPanel::fn_0048c632(std::vector<int> *pList)
{
	std::vector<int>::iterator it = pList->begin();
	for (int count = 0; it != pList->end(); it++, count++)
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(*it);
		if (ship && count < 6 && m_apButton[count])
			((tFleetEntry *)m_apButton[count])->fn_004c36e0(ship->vfunction12());
	}
}
