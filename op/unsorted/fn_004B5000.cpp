// Unit:      unsorted/fn_004B5000.cpp
// Functions: 0x004b52fe to 0x004b5776, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004b550b_owner.h"
#include "unsorted/fn_004D3143.h"

class fn_004d3ef7_object;
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
long fn_004d33a8( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x004b54ba
bool tVarButtonGroup::fn_004b54ba()
{
	if( vfunction1( this ) )
	{
		vfunction11();
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004b54e2
void fn_004b550b_owner::fn_004b54e2()
{
	fn_004d3232( (long)"Alert800", 0, 0, 0, 0 );
	m_1ec->fn_004ad814( m_1ec->field_4ac );
}

// FUNCTION: STARFLEETOP 0x004b550b
void fn_004b550b_owner::fn_004b550b()
{
	m_1f6 = 1;
}

// FUNCTION: STARFLEETOP 0x004b5737
void fn_004b550b_owner::fn_004b5737()
{
	if( m_100 )
	{
		fn_004b5513();
		fn_004d33a8( 0x10031, 1 );
		fn_004d33a8( 0x10032, 1 );
	}
	else
	{
		fn_004b5623();
		fn_004d33a8( 0x10031, 0 );
		fn_004d33a8( 0x10032, 0 );
	}
}
