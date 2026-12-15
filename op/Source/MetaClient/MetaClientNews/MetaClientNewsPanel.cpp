#include "Switch/Switch.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"
#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"
// The class tMetaClientNewsPanel is in MetaClientNewsPanel.h; fMyAddress is named by the
// assertion text at line 83. Empty lines keep the line numbers.











using namespace nStoredProcedureArguments;




























































// FUNCTION: STARFLEETOP 0x005df230
void tMetaClientNewsPanel::fn_005df230()
{
	tNotifyEvent event( 3, 0, -1 );
	tSmartPtr<nSwitch::tAddress>& fMyAddress = f_ac; validate( fMyAddress ); // MATCH-ONLY: DataHandler.h calls it f_ac
	nSwitch::tAddress* address = fMyAddress;
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( address, 3, &event );
}
