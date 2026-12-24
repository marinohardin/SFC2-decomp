// Unit:      unsorted/fn_004CCDC0.cpp
// Functions: 0x004ccdc0 to 0x004cce31, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tPushToggle.h"	// tPushBtn
#include "unsorted/tHKEntry.h"

// tHKButton: a push button of the hot key panel (RTTI: a tPushBtn; type descriptor 0x00854fb8,
// vftables 0x007a53a4 and 0x007a5398). Object size 0x17c: 0x004ccdc0 allocates it and holds the
// constructor inline. Its overrides 0x004ccb97 (slot 42 of 0x007a53a4) and 0x004c8e81 (slot 1 of
// 0x007a5398) are not recovered, so they are not declared.
class tHKButton : public tPushBtn
{
public:
	tHKButton() : field_178( 0 ) {}

	int field_178;	// HYPOTHESIS: the type; the constructor clears it
};

typedef char tHKButton_size_is_0x17c[ sizeof( tHKButton ) == 0x17c ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x004ccdc0
tHKButton* fn_004ccdc0()
{
	return new tHKButton;
}

// FUNCTION: STARFLEETOP 0x004cce31
tHKEntry* fn_004cce31()
{
	return new tHKEntry;
}
