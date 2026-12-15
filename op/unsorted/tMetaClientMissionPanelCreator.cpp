#include "unsorted/tMetaClientMissionPanelCreator.h"








// FUNCTION: STARFLEETOP 0x005ed7da
tMetaClientMissionPanelCreator::tMetaClientMissionPanelCreator()
    : tMetaClientCreator( "MetaClientMissionPanel" )
{
}

// FUNCTION: STARFLEETOP 0x005ed847
// FUNCTION: STARFLEETOP 0x005ed863
tMetaClientMissionPanelCreator::~tMetaClientMissionPanelCreator()
{
}

// HYPOTHESIS: the original returns the new panel (its result is left in eax); that needs a pointer
// return on tMetaClientCreator::vfunction3.
// FUNCTION: STARFLEETOP 0x005ed86e
void tMetaClientMissionPanelCreator::vfunction3()
{
    new tMetaClientMissionPanel;
}
