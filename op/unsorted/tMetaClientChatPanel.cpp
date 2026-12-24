#include "unsorted/tMetaClientChatPanelCreator.h"
#include "unsorted/tClientChatData.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/fn_004D3143.h"
#include <string>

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

// FUNCTION: STARFLEETOP 0x005fc25a
bool tMetaClientChatPanel::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_005d3c14();
	guard.Leave();
	return false;
}

void fn_004be0d0();
void fn_004be3e3();

extern std::string g_s00c39a48;

// FUNCTION: STARFLEETOP 0x005fc416
void fn_005fc416()
{
	fn_00607d61()->fn_0060a54d()->fn_005e5ee7( 0 );
	fn_004be3e3();
}

// FUNCTION: STARFLEETOP 0x005fc430
void fn_005fc430()
{
	fn_00607d61()->fn_0060a54d()->fn_005e5ee7( 1 );
	fn_004d31ed( g_s00c39a48.c_str(), 1, 0, 800, 600 );
	fn_004be0d0();
}
