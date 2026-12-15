#include "unsorted/tMetaClientChatPanelCreator.h"
#include "unsorted/tClientChatData.h"

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005fc1b5
// FUNCTION: STARFLEETOP 0x005fc1d1
tMetaClientChatPanel::~tMetaClientChatPanel()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d8;
	field_d8 = 0;
}
