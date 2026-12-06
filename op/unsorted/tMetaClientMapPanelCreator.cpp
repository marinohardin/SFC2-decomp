#include "unsorted/tMetaClientMapPanelCreator.h"
#include "unsorted/tMetaClientMapPanel.h"

// The original destructor at 0x005eb7ad only stores the vtable and goes on to ~tMetaClientCreator,
// so the class's own destructor body is empty.
// FUNCTION: STARFLEETOP 0x005eb791
// FUNCTION: STARFLEETOP 0x005eb7ad
tMetaClientMapPanelCreator::~tMetaClientMapPanelCreator()
{
}

// HYPOTHESIS: the original returns the new panel (its result is left in eax); that needs a pointer
// return on tMetaClientCreator::vfunction3.
// FUNCTION: STARFLEETOP 0x005eb7b8
void tMetaClientMapPanelCreator::vfunction3()
{
    new tMetaClientMapPanel;
}
