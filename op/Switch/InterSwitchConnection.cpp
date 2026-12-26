// Unit:      Switch/InterSwitchConnection.cpp

#define SWITCH_CONNECTION_MEMBERS	// MATCH-ONLY: the members of tInterSwitchConnection instead of padding

#include "Common/Exceptions/Validate.h"
#include "Switch/SwitchDirectory.h"

// FUNCTION: STARFLEETOP 0x0071e590
void nSwitch::tInterSwitchConnection::vfunction16()
{
	if( !( field_08 && field_2c == 3 ) )
	{
		nException::tValidationFailed failed( "fSwitchDir.IsValid() && fCurState == kSendPacket",
			"F:\\Projects\\Taldren\\Projects\\Switch\\InterSwitchConnection.cpp", 233 );
		failed.ReportException();
	}
	field_08.Get()->fn_0071fd90( field_30.field_0c, field_30.field_54, field_8c );
	fn_0071e2d0();
}
