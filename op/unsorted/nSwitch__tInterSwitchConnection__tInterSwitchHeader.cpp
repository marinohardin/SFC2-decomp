// Unit:      unsorted/nSwitch__tInterSwitchConnection__tInterSwitchHeader.cpp

#include "Switch/SwitchDirectory.h"

// FUNCTION: STARFLEETOP 0x0071d580
nSwitch::tInterSwitchConnection::tInterSwitchHeader::tInterSwitchHeader() :
	field_54( 0 )
{
}

// The implicit destructor and its deleting destructor, which the vftable holds. The symbol table
// names the two for a std::pair.
// HYPOTHESIS: the bytes agree; the call of the destructor is known to the harness by the pair's name.
// FUNCTION: STARFLEETOP 0x0071d5e0 ??_GtInterSwitchHeader@tInterSwitchConnection@nSwitch@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0071d600 ??1tInterSwitchHeader@tInterSwitchConnection@nSwitch@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0071d650
nSwitch::tInterSwitchConnection::tInterSwitchHeader::tInterSwitchHeader( const tAddress& address, int32 param_2 ) :
	field_0c( address ),
	field_54( param_2 )
{
}
