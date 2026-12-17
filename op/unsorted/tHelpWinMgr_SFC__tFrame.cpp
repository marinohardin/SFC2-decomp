// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/tHelpWinMgr_SFC__tFrame.cpp
// Functions: 0x004c5790 to 0x004c5b33, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHelpWinMgr_SFC.h"

// HYPOTHESIS: the class. The original sign-extends the four corners before the call through
// +0x20, as for int parameters, while tObjBase's slot there takes short ones.
// FUNCTION: STARFLEETOP 0x004c5ad6
void tHelpWinMgr_SFC::tFrame::fn_004c5ad6( const tRect *rect )
{
    vfunction9( rect->left, rect->top, rect->right, rect->bottom );
}

// FUNCTION: STARFLEETOP 0x004c5af7
void tHelpWinMgr_SFC::tFrame::fn_004c5af7( int param_1, int param_2, int param_3 )
{
    // MATCH-ONLY: the two zeros, overwritten below (the compiler drops their stores), so that
    // right is taken from the stored left before bottom is set.
    tRect rect( param_2 - 150, param_3, 0, 0 );
    rect.right = rect.left + 300;
    rect.bottom = param_3;
    field_60->fn_004c5615( param_1, &rect );
}

// FUNCTION: STARFLEETOP 0x004c5b33
bool tHelpWinMgr_SFC::tFrame::vfunction31( c_tListBox_Base_Event *event )
{
    // Types 1 to 7 are the mouse events (tObjBase::vfunction31).
    // HYPOTHESIS: the grouping. The compare sequence tests 7 apart from 4 to 6, and the block
    // order puts the default first.
    switch ( event->field_00 ) {
    default:
        return false;
    case 4:
    case 5:
    case 6:
        return true;
    case 7:
        return true;
    case 1:
    case 2:
    case 3:
    case 8:
        field_64->fn_004c55d9();
        return true;
    }
}
