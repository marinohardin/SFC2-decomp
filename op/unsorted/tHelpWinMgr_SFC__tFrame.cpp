// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/tHelpWinMgr_SFC__tFrame.cpp
// Functions: 0x004c5790 to 0x004c5b33, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHelpWinMgr_SFC.h"

// The class is in unsorted/fn_004c59f9_Owner.h; empty lines keep the line numbers.
#include "unsorted/fn_004c59f9_Owner.h"







extern fn_004c59f9_Owner *g_00c690d0;

#include "unsorted/tSurface.h"

void fn_004c5960( tSurface *surface, const tRect *rect, int color, const tRect *clip );
void fn_004c59ab( tSurface *surface, const tRect *rect, int color, const tRect *clip );
void fn_004c7943( tSurface *surface, tRect *rect, int a, const tRect *area );

// The frame's border: two bevelled edges with three plain lines between them, each one pixel
// further in, then a black line and the filled page.
// FUNCTION: STARFLEETOP 0x004c57d4
void tHelpWinMgr_SFC::tFrame::vfunction8( const tRect *area )
{
    tRect rect( field_34 );
    fn_004c5960( field_14, &rect, 0x6318, area );
    fn_004c59ab( field_14, &rect, 0, area );
    rect.left++;
    rect.right--;
    rect.top++;
    rect.bottom--;
    fn_004c5960( field_14, &rect, 0x7fff, area );
    fn_004c59ab( field_14, &rect, 0x4210, area );
    rect.left++;
    rect.right--;
    rect.top++;
    rect.bottom--;
    fn_004c7943( field_14, &rect, 0x6318, area );
    rect.left++;
    rect.right--;
    rect.top++;
    rect.bottom--;
    fn_004c7943( field_14, &rect, 0x6318, area );
    rect.left++;
    rect.right--;
    rect.top++;
    rect.bottom--;
    fn_004c7943( field_14, &rect, 0x6318, area );
    rect.left++;
    rect.right--;
    rect.top++;
    rect.bottom--;
    fn_004c5960( field_14, &rect, 0x4210, area );
    fn_004c59ab( field_14, &rect, 0x7fff, area );
    rect.left++;
    rect.right--;
    rect.top++;
    rect.bottom--;
    fn_004c5960( field_14, &rect, 0, area );
    fn_004c59ab( field_14, &rect, 0, area );
    rect.left++;
    rect.right--;
    rect.top++;
    rect.bottom--;
    field_14->fn_00675470( 0x7fff, &rect, 0, 1, 0 );
    if ( field_60 )
        field_60->vfunction8( area );
}

// HYPOTHESIS: the frame's drawing method calls this pair of helpers with the
// surface, the border rectangle, the line colour and the clipping rectangle.
// FUNCTION: STARFLEETOP 0x004c5960
void fn_004c5960( tSurface *surface, const tRect *rect, int color, const tRect *clip )
{
    surface->fn_006757f0( color, rect->left, rect->top, rect->right - 1, rect->top, 1, clip );
    surface->fn_006757f0( color, rect->left, rect->top, rect->left, rect->bottom - 2, 1, clip );
}

// FUNCTION: STARFLEETOP 0x004c59ab
void fn_004c59ab( tSurface *surface, const tRect *rect, int color, const tRect *clip )
{
    surface->fn_006757f0( color, rect->left, rect->bottom - 1, rect->right - 1, rect->bottom - 1, 1, clip );
    surface->fn_006757f0( color, rect->right - 1, rect->top + 1, rect->right - 1, rect->bottom - 1, 1, clip );
}

// FUNCTION: STARFLEETOP 0x004c59f9
tRect tHelpWinMgr_SFC::tFrame::vfunction34( tRect r )
{
    tRect rect( r.left - 8, r.top - 8, r.right + 8, r.bottom + 8 );
    const tRect *bounds = &g_00c690d0->field_60->field_34;
    if ( rect.left < bounds->left ) {
        int d = bounds->left - rect.left;
        rect.left += d;
        rect.right += d;
    }
    else if ( rect.right > bounds->right ) {
        // HYPOTHESIS: the original moves the left edge back and the right edge on, so the
        // rectangle widens; the right edge's add is shared with the branch above.
        int d = rect.right - bounds->right;
        rect.left -= d;
        rect.right += d;
    }
    if ( rect.top < bounds->top ) {
        int d = bounds->top - rect.top;
        rect.top += d;
        rect.bottom += d;
    }
    else if ( rect.bottom > bounds->bottom ) {
        int d = rect.bottom - bounds->bottom;
        rect.top -= d;
        rect.bottom -= d;
    }
    fn_004c5ad6( &rect );
    tRect result;
    result.left = rect.left + 8;
    result.right = rect.right - 8;
    result.top = rect.top + 8;
    result.bottom = rect.bottom - 8;
    return result;
}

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
