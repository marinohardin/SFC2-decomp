// Unit:      unsorted/fn_00673000.cpp
// Functions: 0x00673020 to 0x00673850, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tListBox_Base.h"
#include "unsorted/tTigerQ3Glue.h"

// HYPOTHESIS: the types of the arguments and of the global byte.
void fn_00673020( void *arg1, int arg2 );
extern unsigned char g_00c6982c;

// FUNCTION: STARFLEETOP 0x006734b0
void tTigerQ3Glue::fn_006734b0( void *arg1 )
{
	if ( arg1 && field_04[4] && g_00c6982c && field_04[0] )
		fn_00673020( arg1, field_04[0] );
}

// HYPOTHESIS: the type of this global is unknown.
extern char g_00c68ba8;

// HYPOTHESIS: the function answers the address of the global g_00c68ba8.
// FUNCTION: STARFLEETOP 0x00673840
int c_00c68c24_Object::fn_00673840()
{
	return (int)&g_00c68ba8;
}
