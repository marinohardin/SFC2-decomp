#include "unsorted/tMetaClientMissionPanelCreator.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ed7ce
void fn_005ed7ce()
{
    atexit( fn_004bd431 );
}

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
