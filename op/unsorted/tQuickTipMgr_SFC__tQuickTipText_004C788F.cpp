// Unit:      unsorted/tQuickTipMgr_SFC__tQuickTipText_004C788F.cpp
// Functions: 0x004c788f to 0x004c7943, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSurface.h"

// HYPOTHESIS: draws the outline of a rectangle in a colour, clipped to the area.
// FUNCTION: STARFLEETOP 0x004c7943
void fn_004c7943( tSurface *surface, tRect *rect, int a, const tRect *area )
{
	surface->fn_006757f0( a, rect->left, rect->top, rect->right - 1, rect->top, 1, area );
	surface->fn_006757f0( a, rect->left, rect->bottom - 1, rect->right - 1, rect->bottom - 1, 1, area );
	surface->fn_006757f0( a, rect->left, rect->top, rect->left, rect->bottom - 1, 1, area );
	surface->fn_006757f0( a, rect->right - 1, rect->top, rect->right - 1, rect->bottom - 1, 1, area );
}
