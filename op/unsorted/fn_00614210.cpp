// Unit:      unsorted/fn_00614210.cpp
// Functions: 0x00614210 to 0x00614f10, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00614270_owner.h"










// FUNCTION: STARFLEETOP 0x00614210
fn_00614270_owner::fn_00614270_owner()
{
	field_00 = 0;
	field_1c = 0;
	field_20 = 0;
}

// FUNCTION: STARFLEETOP 0x00614270
fn_00614270_owner::~fn_00614270_owner()
{
}

#include "unsorted/fn_00614510_owner.h"
// The class is in the header above; empty lines keep the line numbers.
#include "unsorted/fn_00614330_Owner.h"

// HYPOTHESIS: the original stores field_0c after it pushes the call's argument; this stores it
// before. Everything else matches.
// FUNCTION: STARFLEETOP 0x00614300
fn_00614330_Owner::fn_00614330_Owner()
{
	((LARGE_INTEGER *)&field_10)->QuadPart = 0;
	if ( QueryPerformanceFrequency( (LARGE_INTEGER *)&field_10 ) )
		field_0c = true;
}








// FUNCTION: STARFLEETOP 0x00614510
void fn_00614510_owner::fn_00614510(char a1)
{
	m_4 = a1;
}
