// Unit:      unsorted/nSwitch__tInvalidSwitchID.cpp
// Functions: 0x00726e40 to 0x00726fb0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nSwitch__tInvalidSwitchID.h"

// The deleting destructor and the implicit destructor, emitted with the constructor's vftable.
// FUNCTION: STARFLEETOP 0x00705d10 ??_GtInvalidSwitchID@nSwitch@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0071fd40 ??1tInvalidSwitchID@nSwitch@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00726e40
nSwitch::tInvalidSwitchID::tInvalidSwitchID( int32 switchID, const char* pFile, int32 lineNumber )
	: nException::tBaseException( "", pFile, lineNumber ),
	  field_14( switchID )
{
}
