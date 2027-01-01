// Unit:      Switch/Switch.cpp

#include "Common/Exceptions/Validate.h"
#include "unsorted/g_00c7fd88_Owner.h"

// FUNCTION: STARFLEETOP 0x00713b20
nSwitch::tSwitch* nSwitch::tSwitch::fn_00713b20()
{
	if( !g_00c7fd88_Owner::fSwitch.get() )
	{
		nException::tValidationFailed failed( "fSwitch.get()", "F:\\Projects\\Taldren\\Projects\\Switch\\Switch.cpp", 112 );
		failed.ReportException();
	}
	return g_00c7fd88_Owner::fSwitch.get();
}
