// Unit:      unsorted/fn_00686000.cpp
// Functions: 0x00686060 to 0x006863b0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TCONTROL_SLOT35 1
#include "unsorted/tControl.h"
#include "unsorted/c_tMouseOverBtn_00673ae0_Owner.h"

extern c_tMouseOverBtn_00673ae0_Owner *g_00c690d0;

// FUNCTION: STARFLEETOP 0x00686080
void tControl::vfunction18()
{
	if ( ( field_e0 & 4 ) && g_00c690d0 )
		g_00c690d0->fn_00673ae0( 0 );
	tObjBase::vfunction18();
}

// FUNCTION: STARFLEETOP 0x006860b0
void tControl::vfunction35( c_tObjBase_Field10 *target )
{
	if ( target && ( field_e0 & 4 ) && (void *)target != (void *)g_00c690d0 && g_00c690d0 )
		g_00c690d0->fn_00673ae0( 0 );
	tObjBase::vfunction35( target );
}
