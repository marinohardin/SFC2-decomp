// Unit:      unsorted/fn_00517000.cpp
// Functions: 0x005171b6 to 0x00517edc, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/fn_00514f8b_owner.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005171b6_owner
{
public:
	void fn_005171b6();

	char	pad00[0x60];
	int	m_60;
	int	m_64;
};

// FUNCTION: STARFLEETOP 0x005171b6
void fn_005171b6_owner::fn_005171b6()
{
	m_64 = 1;
	m_60 = 3;
}

// FUNCTION: STARFLEETOP 0x00517db0
void tAIHelmOfficer::fn_00517db0(int aTargetID)
{
	if (field_0x54 != aTargetID && field_0x18 != 3)
	{
		field_0x18 = 1;
		field_0x54 = aTargetID;
		for (int i = 0; i < 4; i++)
			((fn_00514f8b_owner *)&field_0x98_array[i])->fn_00514f8b(
				(const fn_00514f8b_owner *)&tObject_00528a11(field_0x20, 0, i, field_0x54, 0));
		field_0x5c = 0;
		field_0x60 = -1;
		field_0x64 = -1;
		field_0x69 = false;
		field_0x7c = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00517e1a
void tAIHelmOfficer::fn_00517e1a(tPoint3 aPoint)
{
	if (field_0x18 != 3)
	{
		field_0x80 = aPoint;
		field_0x54 = -1;
		field_0x18 = 2;
		for (int i = 0; i < 4; i++)
			((fn_00514f8b_owner *)&field_0x98_array[i])->fn_00514f8b(
				(const fn_00514f8b_owner *)&tObject_00528a11(field_0x20, 0, i, field_0x80, 0));
	}
}

// FUNCTION: STARFLEETOP 0x00517e85
void tAIHelmOfficer::fn_00517e85()
{
	field_0x54 = -1;
	field_0x18 = 3;
	for (int i = 0; i < 4; i++)
		((fn_00514f8b_owner *)&field_0x98_array[i])->fn_00514f8b(
			(const fn_00514f8b_owner *)&tObject_00528a11(field_0x20, 0, i, tPoint3(0.0f, 0.0f, 0.0f), 0));
}
