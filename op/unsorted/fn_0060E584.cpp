// Unit:      unsorted/fn_0060E584.cpp
// Functions: 0x0060e584 to 0x0060e584, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tMapPoint_constructor
#include "unsorted/tMapInfo.h"

// An empty map of 256 by 256 squares.
// FUNCTION: STARFLEETOP 0x0060e584
tMapInfo::tMapInfo()
	: field_00(256, 256), field_04(0), field_06(0)
{
	int i;
	for (i = 0; i < 0x14; i++)
	{
		field_08[i].mSet(0.0f, 0.0f, 0.0f);
		field_f8[i].mSet(0.0f, 0.0f, 0.0f);
		field_1e8[i] = 0;
		field_210[i] = 0;
	}

	for (i = 0; i < 256; i++)
	{
		for (int j = 0; j < 256; j++)
		{
			field_238[i * 256 + j].m_field0 = 0;
			field_238[i * 256 + j].m_field4 = 0;
			field_238[i * 256 + j].m_fieldC = "";
			field_238[i * 256 + j].m_field8 = 0;
		}
	}
}
