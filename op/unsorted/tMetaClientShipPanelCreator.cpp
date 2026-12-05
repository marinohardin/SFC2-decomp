#include "unsorted/tMetaClientShipPanelCreator.h"

// The original destructor at 0x005f44b2 only stores the vtable and goes on to ~tMetaClientCreator,
// so the class's own destructor body is empty.
// FUNCTION: STARFLEETOP 0x005f4496
// FUNCTION: STARFLEETOP 0x005f44b2
tMetaClientShipPanelCreator::~tMetaClientShipPanelCreator()
{
}

// HYPOTHESIS: 0x005f1d27 is the constructor of tMetaClientShipPanel: the creator builds a 0x1cc-byte
// object with it and it sits just before that class's destructors. Only the size is placed.
class tMetaClientShipPanel
{
public:
    tMetaClientShipPanel();

    char m_0x00[0x1cc];
};

// HYPOTHESIS: the original returns the new panel (its result is left in eax); that needs a pointer
// return on tMetaClientCreator::vfunction3.
// FUNCTION: STARFLEETOP 0x005f44bd
void tMetaClientShipPanelCreator::vfunction3()
{
    new tMetaClientShipPanel;
}
