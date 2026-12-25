#include "unsorted/tMetaClientChatPanelCreator.h"
#include "unsorted/tMetaClientChatCtlrC.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/fn_004D3143.h"
#include "Common/Settings.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_0092deb4.h"
#include <string>

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is
// 0x004296c8); with throw() no unwind state is set before the call. The SDK declares no throw().
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005fc090
tMetaClientChatPanel::tMetaClientChatPanel() :
	field_d8( 0 ),
	field_dc( 0 ),
	field_e0( 0 )
{
	fn_005d481f()->GetValue( "ServerSetup/Clients/ChatClient", &field_f8 );
	if( field_f8 )
	{
		field_d8 = new tMetaClientChatCtlrC( this, ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa0b() );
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
