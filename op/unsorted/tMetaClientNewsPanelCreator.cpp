#include "unsorted/tMetaClientNewsPanelCreator.h"
#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"

// FUNCTION: STARFLEETOP 0x005df5d7
tMetaClientNewsPanelCreator::tMetaClientNewsPanelCreator()
    : tMetaClientCreator( "MetaClientNewsPanel" )
{
}

// FUNCTION: STARFLEETOP 0x005df644
// FUNCTION: STARFLEETOP 0x005df660
tMetaClientNewsPanelCreator::~tMetaClientNewsPanelCreator()
{
}

// HYPOTHESIS: the original returns the new panel (eax holds it or 0); the base declares slot 3
// void, as for the other panel creators, so the zero register and the compare differ.
// FUNCTION: STARFLEETOP 0x005df66b
void tMetaClientNewsPanelCreator::vfunction3()
{
    tMetaClientNewsPanel* panel = new tMetaClientNewsPanel;
}
