#define XSTRING_OUT_OF_LINE_ERASE	// MATCH-ONLY: this unit emits no copy of std::wstring::erase
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow and _Copy of basic_string are called, never emitted here
#include <string>
#include <vector>
#define INTERLOCKED_OUT_OF_LINE_TYPE_CONSTRUCTOR	// MATCH-ONLY: the constructor below calls the game's copy (0x005d70a1)
#include "Common/Settings.h"
#include "Common/Thread/Thread.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/WONAPI__ServerContext.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_005d4ee3_class.h"
#include "unsorted/fn_005d6617_owner.h"
#include "unsorted/fn_006cf290_object.h"
#include "unsorted/tWONMemberCallback.h"
#include "unsorted/tWonLogon.h"
// The class is in unsorted/fn_005d4ecf_Object.h; empty lines keep the line numbers.
#include "unsorted/fn_005d4ecf_Object.h"
#include <memory>
#include <stdlib.h>
#include "unsorted/g_00c38958_Owner.h"
#include "unsorted/g_00c38940_Owner.h"
#include "unsorted/g_00c38930_Owner.h"
#include "unsorted/g_00c38920_Owner.h"

// HYPOTHESIS: the atexit registration of a global whose destructor is the empty one at 0x004bd431.
void fn_004bd431();

// HYPOTHESIS: arranges at exit the cleanup at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d4d51
void fn_005d4d51()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the std::auto_ptr that owns the logon object 0x005d5643 returns; its name is not
// known.
// FUNCTION: STARFLEETOP 0x005d4d82
// FUNCTION: STARFLEETOP 0x005d4d76
// FUNCTION: STARFLEETOP 0x005d4d67
std::auto_ptr<fn_005d4ee3_class> g_00c38958_Owner::g_00c38958;

// HYPOTHESIS: the directory path 0x005d5fb4 asks for; its name is not known.
// FUNCTION: STARFLEETOP 0x005d4de6
// FUNCTION: STARFLEETOP 0x005d4dda
// FUNCTION: STARFLEETOP 0x005d4da7
std::wstring g_00c38940_Owner::g_00c38940 = L"/TitanServers/Firewall";

// HYPOTHESIS: the name of the firewall servers' directory entries; its name is not known.
// FUNCTION: STARFLEETOP 0x005d4e4c
// FUNCTION: STARFLEETOP 0x005d4e40
// FUNCTION: STARFLEETOP 0x005d4e0d
std::wstring g_00c38930_Owner::g_00c38930 = L"TitanFirewallDetector";

// HYPOTHESIS: the text the message-of-the-day operation is made with; its name is not known.
// FUNCTION: STARFLEETOP 0x005d4eb2
// FUNCTION: STARFLEETOP 0x005d4ea6
// FUNCTION: STARFLEETOP 0x005d4e73
std::string g_00c38920_Owner::g_00c38920 = "StarFleetCommand2";

// FUNCTION: STARFLEETOP 0x005d4ecf
bool fn_005d4ecf_Object::fn_005d4ecf(const std::string& name) const
{
	return m_48.compare(name) == 0;
}

tThreadState *fn_005d4c97();
tSettings *fn_005d481f();
// HYPOTHESIS: widens a string: the constructor below assigns its result to a wide string.
std::wstring fn_006e23c0( const std::string& text );

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// HYPOTHESIS: the text the patch object is made with, through the pointer at 0x00874000.
extern const char* g_00874000;

// HYPOTHESIS: the first value of every status; its name in the service's enumeration is not known.
#define FN_005D4EE3_STATUS ( (WONAPI::WONStatus)100004 )

// Reads the directory servers from the settings and makes the completions of the operations.
// MATCH-ONLY: the casts: the completions' members are claimed on a placeholder class, and the
// counted pointers take any counted object.
// FUNCTION: STARFLEETOP 0x005d4ee3
fn_005d4ee3_class::fn_005d4ee3_class() :
	tOptex( fn_005d4c97()->DefaultThreadObjectUse(), 4000 ),
	field_014( false ),
	field_015( false ),
	field_024_index( 0 ),
	field_05c( NULL ),
	field_064( FN_005D4EE3_STATUS ),
	field_084( FN_005D4EE3_STATUS ),
	field_0a4( FN_005D4EE3_STATUS ),
	field_0c4( FN_005D4EE3_STATUS ),
	field_0e4( FN_005D4EE3_STATUS ),
	field_104( FN_005D4EE3_STATUS ),
	field_124( FN_005D4EE3_STATUS ),
	field_144( FN_005D4EE3_STATUS ),
	field_164( false ),
	field_165( false ),
	field_166( false ),
	field_170( g_00874000 ),
	field_180( NULL ),
	field_1a8( NULL ),
	field_1ac( reinterpret_cast< fn_005d5870_session* >( new tHeartbeatTimer ) ),
	field_1b0( NULL )
{
	typedef tWONMemberCallback< tWonLogon, WONAPI::SmartPtr< WONAPI::AsyncOp > > iCompletion;
	typedef void (tWonLogon::*iCompletionFunction)( WONAPI::SmartPtr< WONAPI::AsyncOp > );

	std::string serverPath;
	fn_005d481f()->GetValue( "ServerSetup/WONDirectoryServer/ServerPath", &serverPath );
	field_038 = fn_006e23c0( serverPath );

	std::vector<std::string> addresses;
	fn_005d481f()->GetList( "ServerSetup/WONDirectoryServer/Addresses", &addresses, NULL );

	field_060 = reinterpret_cast< fn_0046de63_object* >( new WONAPI::ServerContext );

	for( unsigned int i = 0; i < addresses.size(); i++ )
		reinterpret_cast< WONAPI::ServerContext* >( field_060.get() )->fn_006de3a0(
			fn_006cf290_object( addresses[i] ) );
	field_020 = reinterpret_cast< fn_0046de63_object* >( new WONAPI::ServerContext );

	field_018 = reinterpret_cast< fn_0046de63_object* >( new iCompletion( (tWonLogon*)this,
		reinterpret_cast< iCompletionFunction >( &fn_005d6617_owner::fn_005d6173 ) ) );
	field_01c = reinterpret_cast< fn_0046de63_object* >( new iCompletion( (tWonLogon*)this,
		reinterpret_cast< iCompletionFunction >( &fn_005d6617_owner::fn_005d6553 ) ) );
	reinterpret_cast< fn_005d91cc_object& >( field_048 ) = reinterpret_cast< fn_0046de63_object* >( new iCompletion( (tWonLogon*)this,
		reinterpret_cast< iCompletionFunction >( &fn_005d6617_owner::fn_005d6617 ) ) );
	reinterpret_cast< fn_005d91cc_object& >( field_1a4 ) = reinterpret_cast< fn_0046de63_object* >( new iCompletion( (tWonLogon*)this,
		reinterpret_cast< iCompletionFunction >( &fn_005d6617_owner::fn_005d6872 ) ) );
}
