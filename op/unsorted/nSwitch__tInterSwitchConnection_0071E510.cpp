// Unit:      unsorted/nSwitch__tInterSwitchConnection_0071E510.cpp
// Functions: 0x0071e510 to 0x0071e510, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_CONNECTION_MEMBERS	// MATCH-ONLY: the members of tInterSwitchConnection instead of padding

#include "unsorted/fn_00428430_vector.h"	// MATCH-ONLY: the buffer's Write calls the game's range insert (0x00428430)
#include "Switch/SwitchDirectory.h"

// FUNCTION: STARFLEETOP 0x0071e510
int32u nSwitch::tInterSwitchConnection::fn_0071e510( int32u size, const byte* data )
{
	int32u used = field_88 - field_8c.Size();
	if( used > size )
	{
		used = size;
	}

	field_8c.Write( data, used );
	if( field_8c.Size() == field_88 )
	{
		fn_0071e2d0();
	}
	return used;
}
