// Unit:      unsorted/tMetaClientPlayerListPanelCreator.cpp
// Functions: 0x0060445b to 0x006044ef, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientPlayerListPanelCreator.h"
#include "unsorted/tMetaClientPlayerListPanel.h"

// FUNCTION: STARFLEETOP 0x0060445b
tMetaClientPlayerListPanelCreator::tMetaClientPlayerListPanelCreator()
	: tMetaClientCreator("MetaClientPlayerListPanel")
{
}

// MATCH-ONLY: the destructor is empty; its 11 bytes are the vtable store and the call to the base
// destructor that VC6 generates around an empty body. The deleting destructor and the destructor
// itself both come from this definition.
// FUNCTION: STARFLEETOP 0x006044c8
// FUNCTION: STARFLEETOP 0x006044e4
tMetaClientPlayerListPanelCreator::~tMetaClientPlayerListPanelCreator()
{
}

// HYPOTHESIS: not exact: the original returns the new panel (a null-checked result is left in
// eax); the base declares the slot as void, so it is discarded here.
// FUNCTION: STARFLEETOP 0x006044ef
void tMetaClientPlayerListPanelCreator::vfunction3()
{
	new tMetaClientPlayerListPanel;
}
