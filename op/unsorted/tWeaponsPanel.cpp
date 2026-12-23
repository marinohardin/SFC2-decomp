// Unit:      unsorted/tWeaponsPanel.cpp
// Functions: 0x0048d683 to 0x0048dce2, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/fn_004D3143.h"

class fn_004d3ef7_object;
#include "unsorted/tVisObject.h"

fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
bool fn_004d31b2( long arg1, long arg2 );
void fn_0048d7e7();

extern tVarButtonGroup* g_00916f60;
extern tVarButtonGroup* g_00916f64;
extern tVarButtonGroup* g_00916f68;
extern tVarButtonGroup* g_00916f6c;
extern tVarButtonGroup* g_00916f70;

// HYPOTHESIS: the five globals (0x00916f60 on) hold the weapon layout button groups; the
// arguments are the two parent objects handed to the control factory.
// FUNCTION: STARFLEETOP 0x0048d6f8
void fn_0048d6f8( long arg1, long arg2 )
{
	g_00916f60 = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayout", (long) "A3_TEMPLATE", arg2, 0, 0 ) );
	g_00916f64 = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayout2", (long) "A3_TEMPLATE", arg2, 0, 0 ) );
	g_00916f68 = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayout3", (long) "A3_TEMPLATE", arg2, 0, 0 ) );
	g_00916f6c = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayoutA", (long) "A3_TEMPLATE", arg1, 0, 0 ) );
	g_00916f70 = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayoutB", (long) "A3_TEMPLATE", arg1, 0, 0 ) );
	fn_004d31b2( (long) "WeapPnlIcons", 0 );
	fn_004d3340( "WeapPnlIcons" );
	fn_0048d7e7();
}
