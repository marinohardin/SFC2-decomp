#include "Common/Exceptions/Validate.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tServCharacter.h"

#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"
// The class is in unsorted/nAsyncMissionProcedures__tMatchCharacter.h; empty lines keep the line numbers.

















namespace nAsyncMissionProcedures
{

// FUNCTION: STARFLEETOP 0x0057e070
void nAsyncMissionProcedures::tMatchCharacter::fn_0057e070( std::vector<tPoliticalTensionVector>::iterator& position )
{
	// 0x005434a3 returns the character's dword at +0x110.
	const unsigned int value = field_4c.field_110;
	position = field_1c8.field_0x48.begin();
	while( position != field_1c8.field_0x48.end() )
	{
		if( value == position->field_0xc )
			return;
		++position;
	}

	nException::tValidationFailed failed( "0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_MatchCharacterProcedure.cpp", 635 );
	failed.ReportException();
}

}
