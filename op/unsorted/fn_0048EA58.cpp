// Unit:      unsorted/fn_0048EA58.cpp
// Functions: 0x0048ea58 to 0x0048ea58, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tFighterRearmEntry.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tShuttleConversionPanel.h"

extern tEntityMgr g_008e1060;
extern tObjBase *g_00916f7c;

// HYPOTHESIS: a member of the panel: it uses the entries at +0x2c and the rows at +0x50 and +0x58.
// It brings the four entries in line with the first four items of the player's shuttle bay.
// HYPOTHESIS: differs only in the two rows' loads (mov cx in the original, movzx here): the last two
// parameters of the entry's constructor are short, not int; declared so, this function is exact.
// FUNCTION: STARFLEETOP 0x0048ea58
void tShuttleConversionPanel::fn_0048ea58()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (ship && ship->field_0xad4)
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)((tShipSystems *)ship->field_0xad4)->vfunction89();
		if (bay)
		{
			const float *items[4];
			unsigned short count = 0;
			int i;
			for (i = 0; i < 4; i++)
			{
				items[i] = (const float *)bay->vfunction139(i);
				if (items[i])
					count++;
				else if (m_2c[i])
				{
					delete m_2c[i];
					m_2c[i] = 0;
				}
			}
			for (i = 0; i < count; i++)
			{
				if (m_2c[i])
					m_2c[i]->fn_0048ed0a(items[i]);
				else
					m_2c[i] = new tFighterRearmEntry(items[i], (long)g_00916f7c, i + 1, m_58[i], m_50[i]);
			}
			// The original leaves an entry it moves up in its old place as well; kept.
			for (i = 0; i < count; i++)
			{
				if (!m_2c[i] && i + 1 < count && m_2c[i + 1])
					m_2c[i] = m_2c[i + 1];
			}
		}
	}
}
