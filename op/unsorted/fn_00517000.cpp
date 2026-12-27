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

// FUNCTION: STARFLEETOP 0x005171c5
void tAIHelmOfficer::fn_005171c5()
{
	field_0x69 = false;
	switch (field_0x70)
	{
	case 0:
		switch (field_0x6c)
		{
		case 0:
			field_0x64 = field_0x60 = 2;
			break;
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
			((fn_005171b6_owner *)this)->fn_005171b6();
			break;
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 1:
		switch (field_0x6c)
		{
		case 1:
			field_0x60 = 2;
			field_0x64 = 1;
			break;
		case 2:
		case 3:
			field_0x64 = field_0x60 = 1;
			break;
		case 0:
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 2:
		switch (field_0x6c)
		{
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
			((fn_005171b6_owner *)this)->fn_005171b6();
			break;
		case 0:
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 3:
		switch (field_0x6c)
		{
		case 0:
			field_0x69 = true;
			field_0x64 = field_0x60 = 2;
			break;
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
			((fn_005171b6_owner *)this)->fn_005171b6();
			break;
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 4:
		switch (field_0x6c)
		{
		case 0:
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
			((fn_005171b6_owner *)this)->fn_005171b6();
			break;
		case 4:
		case 5:
			field_0x64 = field_0x60 = 3;
			break;
		}
		break;
	case 5:
		switch (field_0x6c)
		{
		case 0:
		case 1:
		case 2:
			field_0x64 = field_0x60 = 1;
			break;
		case 3:
		case 4:
			field_0x64 = field_0x60 = 3;
			break;
		case 5:
			field_0x60 = 2;
			field_0x64 = 3;
			break;
		}
		break;
	}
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

// FUNCTION: STARFLEETOP 0x00517edc
void tAIHelmOfficer::fn_00517edc( tObject_00525081 *aFormation )
{
	field_0x140 = aFormation;
	field_0x18 = aFormation ? 4 : 0;
}
