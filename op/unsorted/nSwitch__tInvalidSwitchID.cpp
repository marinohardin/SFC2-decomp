// Unit:      unsorted/nSwitch__tInvalidSwitchID.cpp
// Functions: 0x00726e40 to 0x00726fb0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nSwitch__tInvalidSwitchID.h"
#include "Common/Log/LogStream.h"

// The deleting destructor and the implicit destructor, emitted with the constructor's vftable.
// FUNCTION: STARFLEETOP 0x00705d10 ??_GtInvalidSwitchID@nSwitch@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0071fd40 ??1tInvalidSwitchID@nSwitch@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00726e40
nSwitch::tInvalidSwitchID::tInvalidSwitchID( int32 switchID, const char* pFile, int32 lineNumber )
	: nException::tBaseException( "", pFile, lineNumber ),
	  field_14( switchID )
{
}

// FUNCTION: STARFLEETOP 0x00726e70
void nSwitch::tInvalidSwitchID::ReportException( const char* caughtDescription ) throw()
{
	nLog::error << "An Invalid SwitchID, " << field_14 << " was used" << std::endl
		<< "Exception Caught: " << caughtDescription << std::endl
		<< "in " << fpFileName << "(" << fLineNumber << ")" << nLog::report;
}
