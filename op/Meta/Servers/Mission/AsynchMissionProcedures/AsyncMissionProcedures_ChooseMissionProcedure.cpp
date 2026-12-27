// Unit:      Meta/Servers/Mission/AsynchMissionProcedures/AsyncMissionProcedures_ChooseMissionProcedure.cpp
// Functions: 0x005783e5 to 0x0057a42f, 27 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0057e0d4_relay.h"
#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"
#include "unsorted/nSwitch__tAddress__tStatusChangeInfo.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// HYPOTHESIS: the callback for the address's status changes: when the value at +4 is 1, it
// logs and tells the relay.
// FUNCTION: STARFLEETOP 0x00579e4c
void nAsyncMissionProcedures::tChooseMission::fn_00579e4c( nSwitch::tAddress::tStatusChangeInfo info )
{
	if( info.field_0 && info.field_0.Get()->fn_00717a90() )
	{
		switch( info.field_4 )
		{
		case 1:
			fn_00404e8a( nLog::info, field_1e4 ) << "Has disconnected -> Ending..." << nLog::report;
			( (fn_0057e0d4_relay*)field_48 )->fn_slot12( field_40 );
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0057a272
void nAsyncMissionProcedures::tChooseMission::fn_0057a272( std::vector<tPoliticalTensionMatrix::tPoliticalTensionVector>::iterator& position )
{
	// 0x005434a3 returns the character's dword at +0x110.
	const int value = ( (fn_005430ad_owner*)&field_74 )->fn_005434a3();
	for( position = field_200.field_0x48.begin(); position != field_200.field_0x48.end(); ++position )
	{
		if( value == position->field_0xc )
			return;
	}

	nException::tValidationFailed failed( "0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_ChooseMissionProcedure.cpp", 1063 );
	failed.ReportException();
}
