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
