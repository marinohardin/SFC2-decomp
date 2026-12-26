//	tRadioGroup.cpp: tRadioGroup.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tFleetEntry.h"

// The analysis splits off the first ten bytes of this constructor (its exception-frame prolog).
// Partial until tVisNotifiee is declared in full (see the note in tFleetEntry.h).
// FUNCTION: STARFLEETOP 0x004befa2
tRadioGroup::tRadioGroup()
{
	field_104 = 0;
	field_10c = 0;
	field_108 = 0;
}

// FUNCTION: STARFLEETOP 0x004bf016
int tRadioGroup::vfunction20()
{
	return field_10c;
}

// FUNCTION: STARFLEETOP 0x004bf01d
void tRadioGroup::vfunction21(int n)
{
	vfunction41(n);
}

// FUNCTION: STARFLEETOP 0x004bf02c ??_GtRadioGroup@@UAEPAXI@Z

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x004bf048 ??1tRadioGroup@@UAE@XZ

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004bf510 ??_EtRadioGroup@@WNE@AEPAXI@Z
