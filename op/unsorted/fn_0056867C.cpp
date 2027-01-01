// Unit:      unsorted/fn_0056867C.cpp
// Functions: 0x0056867c to 0x00568699, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004bd431_Object.h"
#include "Tiger/tbasic.h"
#include "unsorted/fn_005686b8_owner.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00568670 _$E3
fn_004bd431_Object g_00568670_object;

// The two constructors of a repair record; the start-up code at 0x0056887a makes the 35 records at
// 0x00c38500 with them.
// FUNCTION: STARFLEETOP 0x0056867c
fn_005686b8_owner::fn_005686b8_owner( int offset, int param_2, char param_3 )
{
	fKind = 0;
	m_04 = param_2;
	m_08 = param_3;
	fOffset = offset;
}

// FUNCTION: STARFLEETOP 0x00568699
fn_005686b8_owner::fn_005686b8_owner( bool param_1, int param_2, char param_3 )
{
	m_04 = param_2;
	m_08 = param_3;
	fKind = ( param_1 == false ) + 1;
}
