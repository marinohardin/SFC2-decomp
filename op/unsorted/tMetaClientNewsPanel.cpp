#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"
#include "unsorted/tMetaClientNewsCtlrC.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005df0a3
// FUNCTION: STARFLEETOP 0x005df0bf
tMetaClientNewsPanel::~tMetaClientNewsPanel()
{
	tOptex::tGuard guard( &field_b8 );
	delete field_d8;
	field_d8 = 0;
}
