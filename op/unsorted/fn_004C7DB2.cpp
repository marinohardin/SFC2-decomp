// Unit:      unsorted/fn_004C7DB2.cpp
// Functions: 0x004c7db2 to 0x004c7e19, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPushBtnBase.h"

// MATCH-ONLY: the destructor expands tButton's (0x004c1847), which unsorted/tButton.cpp defines.
inline tButton::~tButton()
{
}

// FUNCTION: STARFLEETOP 0x004c7e19
// FUNCTION: STARFLEETOP 0x004c7db7
inline tPushBtnBase::~tPushBtnBase()
{
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line. It is inline, as
// unsorted/fn_00687000.cpp also expands it.
#pragma inline_depth( 0 )
void fn_004c7db7_use( tPushBtnBase *button )
{
	button->tPushBtnBase::~tPushBtnBase();
}
#pragma inline_depth()

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c8e6b ??_EtPushBtnBase@@WBBA@AEPAXI@Z
