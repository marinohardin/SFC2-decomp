// Unit:      unsorted/tMedalsPanelCreator.cpp
// Functions: 0x00601165 to 0x006011f9, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMedalsPanelCreator.h"
#include "unsorted/tMedalsPanel.h"

// HYPOTHESIS: the original leaves the new object in eax; the base declares the slot as void, so
// it is discarded here.
// FUNCTION: STARFLEETOP 0x006011f9
void tMedalsPanelCreator::vfunction3()
{
	new tMedalsPanel;
}
