// Unit:      unsorted/fn_00433B83.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tNetControl.h"
#include "unsorted/fn_0060f640_str.h"

extern int g_008f5b3c;	// HYPOTHESIS: the network mode
extern int g_008f5b80;	// HYPOTHESIS: a set of flags
extern fn_0060f640_str g_008f5b2c;

// FUNCTION: STARFLEETOP 0x00433c46
void tNetControl::fn_00433c46()
{
	if( g_008f5b3c )
	{
		field_8D00->fn_vtbl_90();
		field_8D00->fn_vtbl_0C();
		g_008f5b3c = 0;
		g_008f5b80 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x00433c7e
void tNetControl::fn_00433c7e( int a, int b )
{
	field_8D00->fn_vtbl_2C( 0x20000000, &g_008f5b2c, b, a, 10 );
}

// FUNCTION: STARFLEETOP 0x00433f49
void tNetControl::fn_00433f49( unsigned int n )
{
	if( n > field_8CD4 )
		field_8CD4 = n;
}

// FUNCTION: STARFLEETOP 0x00433fca
void tNetControl::fn_00433fca( int a )
{
	field_8D00->fn_vtbl_48( a );
}
