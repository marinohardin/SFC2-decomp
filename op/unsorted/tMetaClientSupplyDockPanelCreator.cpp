// Unit:      unsorted/tMetaClientSupplyDockPanelCreator.cpp
// Functions: 0x005f6cde to 0x005f6d72, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientSupplyDockPanelCreator.h"

// The constructor at 0x005f4e14 stores the vtable ??_7tMetaClientSupplyDockPanel (0x007b57b4);
// the 0x1cc size is the operator new argument below. The members are not recovered.
class tMetaClientSupplyDockPanel
{
public:
	tMetaClientSupplyDockPanel();

	char	pad00[0x1cc];
};

// FUNCTION: STARFLEETOP 0x005f6cde
tMetaClientSupplyDockPanelCreator::tMetaClientSupplyDockPanelCreator()
	: tMetaClientCreator("MetaClientSupplyDockPanel")
{
}

// FUNCTION: STARFLEETOP 0x005f6d4b
// FUNCTION: STARFLEETOP 0x005f6d67
tMetaClientSupplyDockPanelCreator::~tMetaClientSupplyDockPanelCreator()
{
}

// HYPOTHESIS: the original returns the new object (a null-checked result is left in eax); the
// base declares the slot as void, so it is discarded here.
// FUNCTION: STARFLEETOP 0x005f6d72
void tMetaClientSupplyDockPanelCreator::vfunction3()
{
	new tMetaClientSupplyDockPanel;
}
