// Unit:      unsorted/tWeaponsPanel.cpp
// Functions: 0x0048d683 to 0x0048dce2, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/fn_004D3143.h"

class fn_004d3ef7_object;
#include "unsorted/tVisObject.h"
#include "unsorted/tArea3Panel.h"

#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;
// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

class tWeaponsPanel : public tArea3Panel
{
public:
	virtual void vfunction4();
	// HYPOTHESIS: vtable slot 5, called with no arguments after the ship changes.
	virtual void vfunction6();

	// HYPOTHESIS: names and the gap at +0x08 are unknown; offsets from 0x0048dce2.
	long field_08;
	tObject_00423831_entity* field_0c;
	double field_10;
};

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

// FUNCTION: STARFLEETOP 0x0048dce2
void tWeaponsPanel::vfunction4()
{
	double now = g_00c7c148;
	if (now - field_10 < 201234.0)
		return;

	fn_0090be9c_type *pRate = g_0090be9c;
	field_10 = (double)pRate->vfunction7() / (double)pRate->field_20 * 109991.0 + now;

	// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
	tObject_00423831_entity *pShip = g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (pShip != field_0c) {
		field_0c = pShip;
		vfunction6();
		vfunction2();
	}
}
