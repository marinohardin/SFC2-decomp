#include "unsorted/tMessageDialog.h"
#include "unsorted/fn_005fa6c4_owner.h"
#include "unsorted/fn_0060a54d_class.h"

// MATCH-ONLY: The original only installs the derived vftable and calls ~tMessageDialog.
// FUNCTION: STARFLEETOP 0x00600b2e
// FUNCTION: STARFLEETOP 0x00600bda
tMessageDialogGlobal::~tMessageDialogGlobal()
{
}

// Shows a message without a title, when the flag at +0xfc of what 0x00607d61 returns is set.
// MATCH-ONLY: the cast names 0x005fa6c4 by the class it is claimed with.
// FUNCTION: STARFLEETOP 0x00600b4a
void tMessageDialogGlobal::fn_00600b4a( const std::string& message, int param_2, char param_3 )
{
	if( ( (fn_005fa6c4_owner*)fn_00607d61() )->fn_005fa6c4() )
	{
		dc_SetTitle( &std::string( "" ) );
		dc_SetMessage( (void*)&message );
		dc_ShowMessage( param_2, param_3 );
	}
}
