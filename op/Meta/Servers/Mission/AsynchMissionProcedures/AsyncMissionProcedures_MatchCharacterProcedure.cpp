#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_005430ad_owner.h"

#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"
// The class is in unsorted/nAsyncMissionProcedures__tMatchCharacter.h; empty lines keep the line numbers.

















std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

namespace nAsyncMissionProcedures
{

// FUNCTION: STARFLEETOP 0x0057df68
void nAsyncMissionProcedures::tMatchCharacter::vfunction5()
{
	fn_00404e8a( nLog::info, field_1ac ) << "Finished MM" << nLog::report;
}

// FUNCTION: STARFLEETOP 0x0057e070
void nAsyncMissionProcedures::tMatchCharacter::fn_0057e070( std::vector<tPoliticalTensionVector>::iterator& position )
{
	// 0x005434a3 returns the character's dword at +0x110.
	const int value = ( (fn_005430ad_owner*)&field_4c )->fn_005434a3();
	for( position = field_1c8.field_0x48.begin(); position != field_1c8.field_0x48.end(); ++position )
	{
		if( value == position->field_0xc )
			return;
	}

	nException::tValidationFailed failed( "0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_MatchCharacterProcedure.cpp", 635 );
	failed.ReportException();
}

}
