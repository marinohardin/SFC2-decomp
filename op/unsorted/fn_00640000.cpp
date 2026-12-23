// Unit:      unsorted/fn_00640000.cpp
// Functions: 0x00640580 to 0x006406dc, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "Tiger/tclock.h"

// FUNCTION: STARFLEETOP 0x00640580
iTruth tClockPart::Test_tClockPart( void )
{
	try	{ tClockPart *test = tClockPart::Search_tClockPart(); }
	catch (tPartBindingException)	{ return kFalse; }
	return kTrue;
}

// FUNCTION: STARFLEETOP 0x00640640
iTruth tDebugPart::Test_tDebugPart( void )
{
	try	{ tDebugPart *test = tDebugPart::Search_tDebugPart(); }
	catch (tPartBindingException)	{ return kFalse; }
	return kTrue;
}
