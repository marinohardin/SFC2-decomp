// Unit:      unsorted/tMetaClientHelpListPanel.cpp
// Functions: 0x00605390 to 0x006057df, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientHelpListPanelCreator.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
    if( fNeedToLeave )
    {
        fOptex->Leave();
    }
}

// The original also calls 0x006060ba on the member at +0x144 under the lock and destroys the
// members at +0xd8 and +0x144; those classes cannot be declared here yet (see the class).
// FUNCTION: STARFLEETOP 0x00605390
// FUNCTION: STARFLEETOP 0x006053ac
tMetaClientHelpListPanel::~tMetaClientHelpListPanel()
{
    tOptex::tGuard guard( &field_b8 );

    delete field_140;
    field_140 = 0;

    if( field_15c )
    {
        delete field_15c;
    }
}
