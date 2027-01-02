// Unit:      unsorted/tHelpWinMgr_SFC__tMyBrowser.cpp
// Functions: 0x004c56b9 to 0x004c576f, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHelpWinMgr_SFC.h"

// FUNCTION: STARFLEETOP 0x004c56b9
void tHelpWinMgr_SFC::tMyBrowser::vfunction9( int left, int top, int right, int bottom )
{
    tObjBase::vfunction9( left, top, right, bottom );
}

// FUNCTION: STARFLEETOP 0x004c56d1
tHelpWinMgr_SFC::tFrame::tFrame( tHelpWinMgr_SFC *param_1 )
{
    field_64 = param_1;
    field_60 = new tMyBrowser;
    vfunction5( field_60 );
}

// FUNCTION: STARFLEETOP 0x004c5744
void tBrowser::vfunction24( const tString &s )
{
    field_68 = s;
}

// The browser's destructors are the compiler's; the frame's constructor emits the vftable.
// FUNCTION: STARFLEETOP 0x004c576f ??_GtMyBrowser@tHelpWinMgr_SFC@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004c578b ??1tMyBrowser@tHelpWinMgr_SFC@@UAE@XZ
