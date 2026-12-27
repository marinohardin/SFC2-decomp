// Unit:      Meta/Servers/Mission/AsynchMissionProcedures/AsyncMissionProcedures_ChooseMissionProcedure.cpp
// Functions: 0x005783e5 to 0x0057a42f, 27 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/BaseException.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0057e0d4_relay.h"
#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"
#include "unsorted/nSwitch__tAddress__tStatusChangeInfo.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Defined in unsorted/fn_0053F000.cpp.
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );

using nException::tBaseException;

// HYPOTHESIS: the callback of the timer at +0x570: the wait for the other humans is over. Those of
// the mission's teams that have not accepted (their IDs are not in the vector at +0x528) are
// reported and handed to 0x00579fcd, and the procedure goes on.
// MATCH-ONLY: the linker folded tID::GetObjectID with tBaseException::GetFile (0x006fd600); the
// cast reaches it under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005788c0
void nAsyncMissionProcedures::tChooseMission::fn_005788c0( unsigned long param_1 )
{
	fn_00404e8a( nLog::info, field_1e4 ) << "Timed out waiting on humans accepting mission" << nLog::report;
	field_570->StopTimer();

	if( field_568 != 0 )
	{
		for( std::vector< tTeamInfo >::iterator i = field_340.field_0c.field_10.begin(); i != field_340.field_0c.field_10.end(); ++i )
		{
			nDatabase::tID id = i->field_60.field_0x1c;
			if( !id.IsValid() || id == field_580.GetCharacterID() )
				continue;

			bool found = false;
			for( std::vector< nDatabase::tID >::iterator j = field_528.begin(); j != field_528.end(); ++j )
			{
				if( *j == id )
				{
					found = true;
					break;
				}
			}

			tServCharacter* character = fn_0057a3c5( id );
			if( character && !found && character->fn_0054340c() )
			{
				fn_00404e8a( nLog::info, field_1e4 ) << "Human " << (int32u)( (tBaseException&)id ).tBaseException::GetFile() << " refused to reply" << nLog::report;
				fn_00579fcd( id );
			}
		}
	}

	fn_00578cc7();
}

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
