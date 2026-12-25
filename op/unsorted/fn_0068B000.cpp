// Unit:      unsorted/fn_0068B000.cpp
// Functions: 0x0068b3d0 to 0x0068bb00, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tBrowser.h"
#include "unsorted/fn_0068ff60_Root.h"

fn_0068d830_Item *fn_006903f0( fn_0068ff60_Root *root );

// FUNCTION: STARFLEETOP 0x0068b860
void tBrowser::vfunction9( short left, short top, short right, short bottom )
{
	field_34.mSet( left, top, right, bottom );
	// HYPOTHESIS: the browser is the root object of the HTML parse (fn_0068ff60_Root.h).
	( (fn_0068ff60_Root *)this )->fn_0068b7f0( fn_006903f0( (fn_0068ff60_Root *)this ) );
}
