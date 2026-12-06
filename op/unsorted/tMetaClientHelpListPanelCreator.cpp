// Unit:      unsorted/tMetaClientHelpListPanelCreator.cpp
// Functions: 0x00606277 to 0x0060630b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientHelpListPanelCreator.h"

// The class name is the exe's RTTI; the constructor is at 0x006052b6 and the 0x160 size is the
// operator new argument below. The members and bases are not recovered.
class tMetaClientHelpListPanel
{
public:
	tMetaClientHelpListPanel();

	char	pad00[0x160];
};

// FUNCTION: STARFLEETOP 0x00606277
tMetaClientHelpListPanelCreator::tMetaClientHelpListPanelCreator()
	: tMetaClientCreator("MetaClientHelpListPanel")
{
}

// MATCH-ONLY: the destructor is empty; its body is the vtable store and the call to the base
// destructor that VC6 generates around an empty body. The deleting destructor and the destructor
// itself both come from this definition.
// FUNCTION: STARFLEETOP 0x006062e4
// FUNCTION: STARFLEETOP 0x00606300
tMetaClientHelpListPanelCreator::~tMetaClientHelpListPanelCreator()
{
}

// HYPOTHESIS: the original returns the new object (a null-checked result is left in eax); the
// base declares the slot as void, so it is discarded here.
// FUNCTION: STARFLEETOP 0x0060630b
void tMetaClientHelpListPanelCreator::vfunction3()
{
	new tMetaClientHelpListPanel;
}
