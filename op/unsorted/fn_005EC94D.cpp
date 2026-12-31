#include <stdlib.h>
#include <string>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ec937
void fn_005ec937()
{
    atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005ec98c
// FUNCTION: STARFLEETOP 0x005ec980
// FUNCTION: STARFLEETOP 0x005ec94d
std::string g_00c39388 = "MissionRelayNameC";

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005ec99e
tMatrix g_00c39340;

#include <stdio.h>
#include <string.h>

class fn_004d3ef7_object;
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );

#include "unsorted/fn_005eca87_class.h"










// HYPOTHESIS: the file name of a campaign's ending: a letter for the side, then the way it ended.
// FUNCTION: STARFLEETOP 0x005ec9b0
void fn_005eca87_class::fn_005ec9b0( int param_1, char *name, int param_2 )
{
	char letter;
	switch( param_1 )
	{
	case 0: letter = 'F'; break;
	case 1: letter = 'K'; break;
	case 2: letter = 'R'; break;
	case 3: letter = 'L'; break;
	case 4: letter = 'H'; break;
	case 5: letter = 'G'; break;
	case 6: letter = 'I'; break;
	case 7: letter = 'Z'; break;
	case 16: letter = 'O'; break;
	case 8: letter = 'X'; break;
	case 9: letter = 'Y'; break;
	case 10: letter = 'P'; break;
	case 11: letter = 'T'; break;
	case 12: letter = 'B'; break;
	case 13: letter = 'S'; break;
	case 14: letter = 'W'; break;
	case 15: letter = 'C'; break;
	default: return;
	}
	const char *ending;
	switch( param_2 )
	{
	case 8: ending = "End_EmpDie"; break;
	case 4: ending = "End_PlayerDie"; break;
	case 2: ending = "End_Retire"; break;
	default: return;
	}
	sprintf( name, "%c_%s", letter, ending );
}

// FUNCTION: STARFLEETOP 0x005eca87
fn_005eca87_class::fn_005eca87_class( int param_1, int param_2 )
{
	char name[ 20 ];
	fn_005ec9b0( param_1, name, param_2 );
	if( name )
		fn_004d3278( (long) name, 0, 0, 0, 0, 800, 600 );
	field_0.assign( name );
}
