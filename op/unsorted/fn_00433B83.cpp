// Unit:      unsorted/fn_00433B83.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tNetControl.h"

// FUNCTION: STARFLEETOP 0x00433f49
void tNetControl::fn_00433f49( unsigned int n )
{
	if( n > field_8CD4 )
		field_8CD4 = n;
}
