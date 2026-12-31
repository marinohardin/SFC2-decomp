#include <string>

#include "unsorted/tMetaMapControl.h"
#include "unsorted/fn_005eb3c5_class.h"

void fn_004d3306( long arg1 );
void fn_004d3340( const char* name );
// HYPOTHESIS: the free cdecl function of seven arguments claimed in unsorted/fn_004D3143.cpp.
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );

// Defined in unsorted/fn_005EA000.cpp.
#include "unsorted/g_00c391e8_Owner.h"

// FUNCTION: STARFLEETOP 0x005eac36
tMovementArrow::tMovementArrow( const fn_005eb3c5_class &pair )
	: field_14( pair.field_0 ), field_18( pair.field_4 ), field_2c( pair.field_18 ), field_44( pair.field_2c ), field_50( true )
{
	fn_005eacad();
}

// FUNCTION: STARFLEETOP 0x005eacad
void tMovementArrow::fn_005eacad()
{
	field_58 = fn_004d3278( (long) g_00c391e8_Owner::g_00c391e8.c_str(), 0, 0, 0, 0, 800, 600 );
	fn_004d3340( g_00c391e8_Owner::g_00c391e8.c_str() );
	field_54 = new tWinClock;
	field_48 = field_54->GetCurrentSystemTime() + field_44;
	field_60 = field_54->GetCurrentSystemTime();
	field_4c = 0;
	fn_005eaf85();
	field_51 = false;
}

// FUNCTION: STARFLEETOP 0x005eac1a
// FUNCTION: STARFLEETOP 0x005ead53
tMovementArrow::~tMovementArrow()
{
	fn_004d3306( (long) g_00c391e8_Owner::g_00c391e8.c_str() );
	delete field_54;
	field_54 = 0;
}
