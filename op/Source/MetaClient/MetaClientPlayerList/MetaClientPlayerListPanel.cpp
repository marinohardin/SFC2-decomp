#include "Switch/Switch.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/fn_0042a480_object.h"

#include "Source/MetaClient/MetaClientPlayerList/fn_0060a59e_class.h"
// The declaration that stood here is in fn_0060a59e_class.h, shared with the unit that
// defines its function; the blank lines keep this unit's line numbers.





#include "unsorted/tAddressMgr.h"
class fn_0060a54d_class;
fn_0060a54d_class* fn_00607d61();

// HYPOTHESIS: the message the panel handles; its class is not recovered. A type word at +0 and
// a tID source at +8.
class fn_00602e18_message
{
public:
	int32 field_00;
	int32 field_04;
	fn_0042a480_object field_08;
};

#include "unsorted/tMetaClientPlayerListPanel.h"













using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00602e18
void tMetaClientPlayerListPanel::fn_00602e18( fn_00602e18_message* message )
{
	if ( message )
	{
		// HYPOTHESIS: the original's validate text reads chatPanel.
		nSwitch::tAddress* chatPanel = ( (fn_0060a59e_class*)fn_00607d61() )->dc_GetChatPanel();
#line 361
		validate( chatPanel );
		switch ( message->field_00 )
		{
		case 2:
		{
			fn_0042a480_object& character = message->field_08;
			tGetClientCharacterRequest request( fMyAddress, 4, character.FUN_0042a9ba(), 1 );
			( (nSwitch::tSwitch*)field_cc )->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 8, &request );
		}
		}
	}
}
