// Unit:      unsorted/tPlayerInfoPanelCreator.cpp
// Functions: 0x005ff8d3 to 0x005ff967, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPlayerInfoPanelCreator.h"
#include "unsorted/tPlayerInfoPanel.h"

// FUNCTION: STARFLEETOP 0x005ff8d3
tPlayerInfoPanelCreator::tPlayerInfoPanelCreator()
	: tMetaClientCreator("PlayerInfoPanel")
{
}

// FUNCTION: STARFLEETOP 0x005ff940
// FUNCTION: STARFLEETOP 0x005ff95c
tPlayerInfoPanelCreator::~tPlayerInfoPanelCreator()
{
}

// HYPOTHESIS: the original leaves the new object in eax; the base declares the slot as void, so
// it is discarded here.
// FUNCTION: STARFLEETOP 0x005ff967
void tPlayerInfoPanelCreator::vfunction3()
{
	new tPlayerInfoPanel;
}
