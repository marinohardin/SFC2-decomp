// Unit:      unsorted/tMetaClientMissionPanel.cpp
// Functions: 0x005ed022 to 0x005ed351, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMetaClientMissionPanelCreator.h"

extern const char* g_00876e44[7];

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
    if( fNeedToLeave )
    {
        fOptex->Leave();
    }
}

// FUNCTION: STARFLEETOP 0x005ed022
// FUNCTION: STARFLEETOP 0x005ed051
tMetaClientMissionPanel::~tMetaClientMissionPanel()
{
    tOptex::tGuard guard( &field_b8 );

    for ( int i = 0; i < 7; i++ )
    {
        fn_004d35fa( g_00876e44[i] );
    }
}
