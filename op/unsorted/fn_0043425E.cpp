// unsorted/fn_0043425E.cpp: functions of the 4 KB page at 0x0043425e.
// Evidence:  page (functions with no unit or class evidence; original file unknown)

#include "unsorted/tNetControl.h"

// FUNCTION: STARFLEETOP 0x0043452d
void tNetControl::fn_0043452d()
{
	field_8D05 = true;
	field_8D04 = true;
}

// FUNCTION: STARFLEETOP 0x0043453c
void tNetControl::fn_0043453c()
{
	field_8D06 = true;
	field_8D04 = true;
}

// FUNCTION: STARFLEETOP 0x00434568
bool tNetControl::fn_00434568()
{
	return field_8D04;
}

// FUNCTION: STARFLEETOP 0x0043456f
bool tNetControl::fn_0043456f()
{
	return field_8D05;
}
