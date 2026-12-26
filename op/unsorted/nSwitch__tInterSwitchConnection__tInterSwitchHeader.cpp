// Unit:      unsorted/nSwitch__tInterSwitchConnection__tInterSwitchHeader.cpp

#include "unsorted/nSwitch__tInterSwitchConnection__tInterSwitchHeader.h"

// FUNCTION: STARFLEETOP 0x0071d580
nSwitch::tInterSwitchConnection::tInterSwitchHeader::tInterSwitchHeader() :
	field_54( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0071d650
nSwitch::tInterSwitchConnection::tInterSwitchHeader::tInterSwitchHeader( const tAddress& address, int32 param_2 ) :
	field_0c( address ),
	field_54( param_2 )
{
}
