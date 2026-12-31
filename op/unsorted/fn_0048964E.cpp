// Unit:      unsorted/fn_0048964E.cpp
// Functions: 0x0048964e to 0x004896f7, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/s_00844ed0_entry.h"
#include "unsorted/tState_VesselLibrary.h"
#include "unsorted/tValueI.h"

int fn_0046a5cd();

// HYPOTHESIS: a table of control names and their groups, like those of the other states.
extern s_00844ed0_entry g_0084c3b0[19];
// HYPOTHESIS: the name the string value is bound to.
extern const char g_0079fec8[];

// HYPOTHESIS: a global matrix at 0x00916e40; its name is not known.
// FUNCTION: STARFLEETOP 0x0048962b
// FUNCTION: STARFLEETOP 0x0048963c
tMatrix g_00916e40;

// FUNCTION: STARFLEETOP 0x0048964e
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048964e()
{
	m_24 = fn_0046a5cd();
	for ( int i = 0; i < 19; i++ )
		fn_004d35e3( g_0084c3b0[i].name, g_0084c3b0[i].group, 0 );
	fn_004d35ac( &m_2c, "RacePortrait" );
	fn_004d35ac( &m_2c, "RaceLogo" );
	fn_004d35ac( new tValueI<tString>, g_0079fec8 );
	m_1148 = true;
}

// FUNCTION: STARFLEETOP 0x004896f7
void fn_004896f7()
{
	for ( int i = 0; i < 19; i++ )
		fn_004d35fa( g_0084c3b0[i].group );
	fn_004d35bf( "RaceLogo", false );
	fn_004d35bf( "RacePortrait", false );
	delete fn_004d35bf( g_0079fec8, false );
}
