// Unit:      unsorted/fn_00519000.cpp
// Functions: 0x00519895 to 0x00519c02, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIOffensiveOfficer.h"
#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tObject_00523967_member94.h"
#include "unsorted/fn_004285dd_Holder.h"
#include "unsorted/fn_00428cb5_owner.h"
#include "unsorted/fn_00428cbc_owner.h"
#include "unsorted/fn_0051872f_Holder.h"

extern tEntityMgr g_008e1060;
extern const float g_007afe10;

// HYPOTHESIS: the six 12-byte entries of the table at 0x0096e41c, one for each shield; the last
// field is not seen here.
struct g_0096e41c_Entry
{
	int m_00;
	float m_04;
	int m_08;
};
extern g_0096e41c_Entry g_0096e41c[6];

// HYPOTHESIS: the list 0x00519915 fills: 32 entries, then their count.
struct fn_00519915_List
{
	fn_0051872f_Holder m_items[32];
	int m_count;
	void Add(const fn_0051872f_Holder &aItem)
	{
		if (m_count < 32)
		{
			m_items[m_count] = aItem;
			m_count++;
		}
	}
};

// HYPOTHESIS: the officers at 0xfc seen through slots 7 to 9 (offsets 0x18 to 0x20), which
// return the short counts of tAIWeaponOfficer's 0x00513fd8, 0x00514108 and 0x005140c6;
// tAIOfficer.h declares the three slots void.
class c_00519a88_Officer
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual short vfunction7();
	virtual short vfunction8();
	virtual short vfunction9();
};

// FUNCTION: STARFLEETOP 0x00519895
void tAIOffensiveOfficer::fn_00519895()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(field_0x9c);
	if (ship)
	{
		tObject_00523967_member94 *shields = ship->field_0xad4->vfunction94();
		if (shields)
		{
			shields->vfunction88(&g_0096e41c[0].m_04, &g_0096e41c[5].m_04, &g_0096e41c[4].m_04,
				&g_0096e41c[3].m_04, &g_0096e41c[2].m_04, &g_0096e41c[1].m_04);
		}
		else
		{
			g_0096e41c[0].m_04 = 0.0f;
			g_0096e41c[5].m_04 = 0.0f;
			g_0096e41c[4].m_04 = 0.0f;
			g_0096e41c[3].m_04 = 0.0f;
			g_0096e41c[2].m_04 = 0.0f;
			g_0096e41c[1].m_04 = 0.0f;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00519915
void tAIOffensiveOfficer::fn_00519915(fn_00428cb5_owner *param_1, int param_2, int param_3, fn_00519915_List *aList)
{
	param_1->fn_00428c10(fShipID, param_2);
	fn_0051872f_Holder first;
	first.m0 = param_1->fn_00428cb5();
	first.m4 = ((fn_00428cbc_owner *)param_1)->fn_00428cbc();
	float time = g_007afe10;
	int index = field_0xf4->fn_005249e6(param_3, param_2, &time);
	if (index == -1)
		return;
	first.m8 = g_0096e41c[index].m_00;
	first.mc = g_0096e41c[index].m_04;
	aList->Add(first);
	fn_004285dd_Holder event;
	while (param_1->fn_00428e53(&event) && aList->m_count < 32)
	{
		fn_0051872f_Holder item;
		item.m0 = event.m_08;
		item.m4 = event.m_0c;
		item.m10 = event.m_04;
		while (time < event.m_04)
		{
			float step;
			index = field_0xf4->fn_00524a9c(&step);
			time += step;
		}
		item.m8 = g_0096e41c[index].m_00;
		item.mc = g_0096e41c[index].m_04;
		aList->Add(item);
	}
}

// FUNCTION: STARFLEETOP 0x00519a88
short tAIOffensiveOfficer::fn_00519a88()
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((c_00519a88_Officer *)field_0xfc[i])->vfunction7();
	return total;
}

// FUNCTION: STARFLEETOP 0x00519ac3
short tAIOffensiveOfficer::fn_00519ac3(float param_1)
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((tAIWeaponOfficer *)field_0xfc[i])->fn_00514011(param_1);
	return total;
}

// FUNCTION: STARFLEETOP 0x00519b08
short tAIOffensiveOfficer::fn_00519b08()
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((c_00519a88_Officer *)field_0xfc[i])->vfunction8();
	return total;
}

// FUNCTION: STARFLEETOP 0x00519b43
short tAIOffensiveOfficer::fn_00519b43(float param_1)
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((tAIWeaponOfficer *)field_0xfc[i])->fn_00514067(param_1);
	return total;
}

// FUNCTION: STARFLEETOP 0x00519b88
short tAIOffensiveOfficer::fn_00519b88()
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((c_00519a88_Officer *)field_0xfc[i])->vfunction9();
	return total;
}

// HYPOTHESIS: the entries from 15 on of the officers at 0xfc are a second group, which may be
// empty.
// FUNCTION: STARFLEETOP 0x00519bc3
short tAIOffensiveOfficer::fn_00519bc3()
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
	{
		c_00519a88_Officer *officer = (c_00519a88_Officer *)field_0xfc[i + 15];
		if (officer)
			total += officer->vfunction8();
	}
	return total;
}
