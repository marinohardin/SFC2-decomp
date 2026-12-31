// Unit:      unsorted/fn_0045D54C.cpp
// Functions: 0x0045d54c to 0x0045d5d6, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "Tiger/tstring.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tObject_0092deb4.h"

// 0x0045d54c binds thirteen name/group pairs followed by six string values.
extern const char *g_00843918[13][2];
extern const char *g_00843a78[6];

// HYPOTHESIS: a global tMatrix at 0x0090bf90; its name is not known.
// FUNCTION: STARFLEETOP 0x0045d529
// FUNCTION: STARFLEETOP 0x0045d53a
tMatrix g_0090bf90;

// FUNCTION: STARFLEETOP 0x0045d54c
void fn_0045d54c()
{
	int i;
	for ( i = 0; i < 13; i++ )
		fn_004d35e3( g_00843918[i][0], g_00843918[i][1], 0 );

	for ( i = 0; i < 6; i++ )
		fn_004d35ac( new tValueI<tString>, g_00843a78[i] );
}

// FUNCTION: STARFLEETOP 0x0045d5d6
void fn_0045d5d6()
{
	int i;
	for ( i = 0; i < 13; i++ )
		fn_004d35fa( g_00843918[i][1] );

	for ( i = 0; i < 6; i++ )
		delete fn_004d35bf( g_00843a78[i], false );
}
