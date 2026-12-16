//	tSFCFireButton.cpp: tSFCFireButton, the fire button of the weapon panels.
// Evidence:  class (RTTI: tSFCFireButton; original file unknown)

#include "unsorted/tSFCFireButton.h"

// HYPOTHESIS: a global flag, the value of slot 50 while field_181 is clear.
extern bool g_009254f6;

// FUNCTION: STARFLEETOP 0x004caac9
void tSFCFireButton::vfunction48( bool value )
{
	field_190 = value;
}

// FUNCTION: STARFLEETOP 0x004caad6
void tSFCFireButton::vfunction49( bool value )
{
	field_181 = value != 0;
}

// FUNCTION: STARFLEETOP 0x004caae7
bool tSFCFireButton::vfunction50()
{
	if( field_181 )
	{
		return field_190;
	}
	return g_009254f6;
}
