// Unit:      unsorted/tBtnBase.cpp
// Functions: 0x00698ac0 to 0x00698bf0, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include <string.h>
#include "unsorted/tBtnBase.h"

// FUNCTION: STARFLEETOP 0x00698ac0
tBtnBase::tBtnBase()
{
	field_40 &= ~2;
	memset( field_60, 0, sizeof( field_60 ) );
	field_6c_0 = 0;
	field_6c_4 = 0;
	field_6c_5 = 0;
	field_40 |= 4;
}

// FUNCTION: STARFLEETOP 0x00698b00 ??_GtBtnBase@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00698bd0
void tBtnBase::vfunction37()
{
	vfunction18();
	fn_00698b20( 0, 0, 0, 0 );
}
