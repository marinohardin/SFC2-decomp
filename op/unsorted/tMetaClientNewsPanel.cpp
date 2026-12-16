#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"
#include "unsorted/tMetaClientNewsCtlrC.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005df04e
tMetaClientNewsPanel::tMetaClientNewsPanel()
{
	field_d8 = new tMetaClientNewsCtlrC( this );
}

// FUNCTION: STARFLEETOP 0x005df0a3
// FUNCTION: STARFLEETOP 0x005df0bf
tMetaClientNewsPanel::~tMetaClientNewsPanel()
{
	tOptex::tGuard guard( &field_b8 );
	delete field_d8;
	field_d8 = 0;
}

// FUNCTION: STARFLEETOP 0x005df134
bool tMetaClientNewsPanel::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_005d3c14();
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x005df479
void tMetaClientNewsPanel::fn_slot15( void )
{
	field_d8->fn_005dd4bb();
}
