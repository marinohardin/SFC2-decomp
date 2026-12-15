#include "unsorted/tMetaClientShipPanelCreator.h"

// The original destructor at 0x005f44b2 only stores the vtable and goes on to ~tMetaClientCreator,
// so the class's own destructor body is empty.
// FUNCTION: STARFLEETOP 0x005f4496
// FUNCTION: STARFLEETOP 0x005f44b2
tMetaClientShipPanelCreator::~tMetaClientShipPanelCreator()
{
}

// HYPOTHESIS: the original returns the new panel (its result is left in eax); that needs a pointer
// return on tMetaClientCreator::vfunction3.
// FUNCTION: STARFLEETOP 0x005f44bd
void tMetaClientShipPanelCreator::vfunction3()
{
    new tMetaClientShipPanel;
}
