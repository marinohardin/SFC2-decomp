#include "Common/Exceptions/Validate.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tServCharacter.h"

namespace nAsyncMissionProcedures
{

// RTTI and vtable 0x007b3080 give the class and its base.
// HYPOTHESIS: member layout from constructor 0x0057bfd0 and the 0x3b8-byte allocation at 0x0058654b.
class tMatchCharacter : public nSwitch::tAsyncProcedure
{
public:
	typedef tPoliticalTensionMatrix::tPoliticalTensionVector tPoliticalTensionVector;
	void fn_0057e070( std::vector<tPoliticalTensionVector>::iterator& position );

private:
	char field_44[0x08];
	tServCharacter field_4c;
	char field_1ac[0x1c];
	tPoliticalTensionMatrix field_1c8;
	char field_228[0xf8];
	tPreparedMissions field_320;
};

typedef char tMatchCharacter_size_check[ sizeof( tMatchCharacter ) == 0x3b8 ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x0057e070
void tMatchCharacter::fn_0057e070( std::vector<tPoliticalTensionVector>::iterator& position )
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
