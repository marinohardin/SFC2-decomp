// Unit:      Meta/Servers/WonLogon.cpp
// Functions: 0x005d5a6d to 0x005d6258, 16 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow and _Copy of basic_string are called, never emitted here
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "unsorted/WONAPI__AsyncOpWithTracker.h"
#include "unsorted/fn_0055d1a4_string.h"
#include "unsorted/fn_005d479b_owner.h"
#include "unsorted/fn_005d4ecf_Object.h"
#include "unsorted/fn_005d4ee3_class.h"
#include "unsorted/fn_005d6617_owner.h"
#include "unsorted/fn_005d6fea_String.h"
#include "unsorted/fn_005da821_owner.h"
#include "unsorted/fn_006de3a0_owner.h"
#include "unsorted/fn_006e87b0_object.h"
#include "unsorted/tObject_006e3000_shared.h"

// Names from the exe's RTTI, which derives this class from AsyncOpWithTracker; 0x005d5b53 allocates
// 0xc4 bytes.
// HYPOTHESIS: the constructor's parameter; only that it is the address of an object is known.
namespace WONAPI { class GetMOTDOp : public WONAPI::AsyncOpWithTracker
	{
	public:
		GetMOTDOp( const void* param_1 );	// 0x006e4ff0

	private:
		char field_80[ 0xc4 - 0x80 ];
	};
}

// Name from the exe's RTTI; 0x005d5d88 allocates 0x128 bytes. The bases between it and
// AsyncOpWithTracker (ServerRequestOp, ServerOp) are kept in the unnamed bytes.
// HYPOTHESIS: the parameter's type, and the meaning of the two members.
namespace WONAPI { class GetDirOp : public WONAPI::AsyncOpWithTracker
	{
	public:
		GetDirOp( fn_0046de63_object* servers );	// 0x006e8e20

	private:
		char field_80[ 0xdc - 0x80 ];

	public:
		unsigned long field_dc;	// flags
		std::wstring field_e0;	// the directory's path

	private:
		char field_f0[ 0x104 - 0xf0 ];

	public:
		std::list< fn_006e87b0_object* > field_104;	// the entries of the reply

	private:
		char field_110[ 0x128 - 0x110 ];
	};
}

// Name from the exe's RTTI; 0x005d6258 allocates 0xec bytes. As with GetDirOp, the bases in between
// are kept in the unnamed bytes.
// HYPOTHESIS: the parameter's type, and the meaning of the members.
namespace WONAPI { class DetectFirewallOp : public WONAPI::AsyncOpWithTracker
	{
	public:
		DetectFirewallOp( fn_0046de63_object* servers );	// 0x006e4900

	private:
		char field_80[ 0xdc - 0x80 ];

	public:
		unsigned short field_dc;	// the port to test
		long field_e0;	// HYPOTHESIS: a time in seconds

	private:
		char field_e4[ 0xe8 - 0xe4 ];

	public:
		bool field_e8;
	};
}

typedef char GetMOTDOp_size_is_0xc4[ sizeof( WONAPI::GetMOTDOp ) == 0xc4 ? 1 : -1 ];
typedef char GetDirOp_size_is_0x128[ sizeof( WONAPI::GetDirOp ) == 0x128 ? 1 : -1 ];
typedef char DetectFirewallOp_size_is_0xec[ sizeof( WONAPI::DetectFirewallOp ) == 0xec ? 1 : -1 ];

// HYPOTHESIS: the text GetMOTDOp is made with; defined in unsorted/fn_005D4D67.cpp.
#include "unsorted/g_00c38920_Owner.h"

// HYPOTHESIS: the directory path 0x005d5fb4 asks for; it assigns it as a wide string.
#include "unsorted/g_00c38940_Owner.h"

// HYPOTHESIS: the name of the directory entries 0x005d6173 takes the firewall servers from.
#include "unsorted/g_00c38930_Owner.h"

// "Cannot connect to the firewall server."
extern const char g_008742f0[];

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. With the body in view the compiler knows Leave cannot
// throw, so the string getters below keep no unwind state for their return value.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
				::SetEvent( fEvent );
		}
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005d5a6d
bool fn_005d4ee3_class::fn_005d5a6d()
{
	tGuard guard( this );
	// MATCH-ONLY: the original's validate, spelled out with its __FILE__ and __LINE__.
	if( !( ( (fn_005d479b_owner*)&field_064 )->fn_005d479b() == 0 ) )
	{
		nException::tValidationFailed failed(
			"fSetupState == WONAPI::WS_Success",	// field_064
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\WonLogon.cpp", 296 );
		failed.ReportException();
	}
	return field_165;
}

// FUNCTION: STARFLEETOP 0x005d5ae0
bool fn_005d4ee3_class::fn_005d5ae0()
{
	tGuard guard( this );
	// MATCH-ONLY: the original's validate, spelled out with its __FILE__ and __LINE__.
	if( !( ( (fn_005d479b_owner*)&field_064 )->fn_005d479b() == 0 ) )
	{
		nException::tValidationFailed failed(
			"fSetupState == WONAPI::WS_Success",	// field_064
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\WonLogon.cpp", 308 );
		failed.ReportException();
	}
	return field_166;
}

// Starts the operation that gets the message of the day; its completion is field_1a4.
// MATCH-ONLY: the casts reach the callees on the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005d5b53
void fn_005d4ee3_class::fn_005d5b53()
{
	tGuard guard( this );
	WONAPI::SmartPtr< WONAPI::GetMOTDOp > operation( new WONAPI::GetMOTDOp( &g_00c38920_Owner::g_00c38920 ) );
	operation.get()->field_20 = field_1a4.m_00;
	reinterpret_cast< tObject_006e3000_shared* >( operation.get() )->fn_006e08f0( 300000 );
	reinterpret_cast< fn_005d6ef7_object* >( &field_0a4 )->fn_005d6ef7( 100000 );
}

// FUNCTION: STARFLEETOP 0x005d5c03
int fn_005d4ee3_class::fn_005d5c03()
{
	tGuard guard( this );
	if( field_1a8->fn_005da7ae() )
	{
		if( field_1a8->fn_005da7cd() )
			( (fn_005d6ef7_object*)&field_084 )->fn_005d6ef7( 0 );
		else
			( (fn_005d6ef7_object*)&field_084 )->fn_005d6ef7( -1506 );
	}
	return ( (fn_005d479b_owner*)&field_084 )->fn_005d479b();
}

// FUNCTION: STARFLEETOP 0x005d5c7b
int fn_005d4ee3_class::fn_005d5c7b()
{
	tGuard guard( this );
	return ( (fn_005d479b_owner*)&field_0a4 )->fn_005d479b();
}

// FUNCTION: STARFLEETOP 0x005d5cbf
int fn_005d4ee3_class::fn_005d5cbf()
{
	tGuard guard( this );
	return ( (fn_005d479b_owner*)&field_0e4 )->fn_005d479b();
}

// FUNCTION: STARFLEETOP 0x005d5d03
int fn_005d4ee3_class::fn_005d5d03()
{
	tGuard guard( this );
	return ( (fn_005d479b_owner*)&field_124 )->fn_005d479b();
}

// MATCH-ONLY: the cast reaches the callee on the class it is claimed on.
// FUNCTION: STARFLEETOP 0x005d5d47
void fn_005d4ee3_class::fn_005d5d47()
{
	tGuard guard( this );
	field_164 = true;
	reinterpret_cast< fn_005d6617_owner* >( this )->fn_005d63de();
}

// Starts the operation that reads the directory; its completion is field_048.
// MATCH-ONLY: the casts: the members are placed on fn_005d4ee3_class, another view of this object.
// FUNCTION: STARFLEETOP 0x005d5d88
void fn_005d6617_owner::fn_005d5d88()
{
	fn_005d4ee3_class* logon = reinterpret_cast< fn_005d4ee3_class* >( this );
	tGuard guard( this );
	WONAPI::SmartPtr< WONAPI::GetDirOp > operation( new WONAPI::GetDirOp( logon->field_060.m00 ) );
	operation.get()->field_20 = logon->field_048.m_00;
	operation.get()->field_e0 = logon->field_038;
	operation.get()->field_dc |= 0x6000e52;
	reinterpret_cast< tObject_006e3000_shared* >( operation.get() )->fn_006e08f0( 300000 );
}

// Fills the record of the server with that name; false when there is none.
// MATCH-ONLY: the loop is the library's find, spelled out: the comparison is claimed as a member of a
// placeholder class (0x005d4ecf), which the cast reaches.
// FUNCTION: STARFLEETOP 0x005d5e44
bool fn_005d4ee3_class::fn_005d5e44( const std::string& param_1, fn_0045e63a_record* serverInfo )
{
	tGuard guard( this );
	// MATCH-ONLY: the original's validate, spelled out with its __FILE__ and __LINE__.
	if( !( serverInfo != NULL ) )
	{
		nException::tValidationFailed failed( "serverInfo != NULL",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\WonLogon.cpp", 432 );
		failed.ReportException();
	}
	fn_0045e63a_record* last = field_04c._Last;
	fn_0045e63a_record* i = field_04c._First;
	for( ; i != last; ++i )
		if( reinterpret_cast< fn_005d4ecf_Object* >( i )->fn_005d4ecf( param_1 ) )
			break;
	if( i != field_04c._Last )
	{
		*serverInfo = *i;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x005d5ee2
std::string fn_005d4ee3_class::fn_005d5ee2()
{
	tGuard guard( this );
	return field_184;
}

// FUNCTION: STARFLEETOP 0x005d5f4b
std::string fn_005d4ee3_class::fn_005d5f4b()
{
	tGuard guard( this );
	return field_194;
}

// Starts the operation that reads the directory at g_00c38940, unless one has been started or has
// succeeded; its completion is field_018.
// MATCH-ONLY: the casts reach the callees on the classes they are claimed on, and the vector's test on
// the library's class.
// FUNCTION: STARFLEETOP 0x005d5fb4
void fn_005d4ee3_class::fn_005d5fb4()
{
	tGuard guard( this );
	if( ( (fn_005d479b_owner*)&field_064 )->fn_005d479b() == 0 )
		return;
	if( !field_015 && !( (std::vector<long>&)field_028 ).empty() )
	{
		if( ( (fn_005d479b_owner*)&field_104 )->fn_005d479b() != 0 &&
			( (fn_005d479b_owner*)&field_104 )->fn_005d479b() != 100000 )
		{
			WONAPI::SmartPtr< WONAPI::GetDirOp > operation( new WONAPI::GetDirOp( field_060.m00 ) );
			operation.get()->field_20 = field_018.m00;
			operation.get()->field_e0 = g_00c38940_Owner::g_00c38940;
			operation.get()->field_dc |= 0x6000012;
			reinterpret_cast< tObject_006e3000_shared* >( operation.get() )->fn_006e08f0( 300000 );
		}
	}
	else
	{
		( (fn_005d6ef7_object*)&field_104 )->fn_005d6ef7( 0 );
		( (fn_005d6ef7_object*)&field_124 )->fn_005d6ef7( 0 );
	}
}

// Marks the setup as complete once every part of it has succeeded.
// MATCH-ONLY: the casts: the members are placed on fn_005d4ee3_class, another view of this object.
// FUNCTION: STARFLEETOP 0x005d60f0
void fn_005d6617_owner::fn_005d60f0()
{
	fn_005d4ee3_class* logon = reinterpret_cast< fn_005d4ee3_class* >( this );
	tGuard guard( this );
	if( ( (fn_005d479b_owner*)&logon->field_064 )->fn_005d479b() == 100000 &&
		( (fn_005d479b_owner*)&logon->field_0e4 )->fn_005d479b() == 0 &&
		( (fn_005d479b_owner*)&logon->field_124 )->fn_005d479b() == 0 &&
		( (fn_005d479b_owner*)&logon->field_104 )->fn_005d479b() == 0 &&
		!logon->field_164 )
	{
		( (fn_005d6ef7_object*)&logon->field_064 )->fn_005d6ef7( 0 );
	}
}

// MATCH-ONLY: stores a status, for 0x005d6173 alone: with both of its stores made through an inline
// function VC6 keeps this in esi and the operation in edi, as in the original; with direct calls it
// swaps the two. What was inline there is not recovered.
inline void fn_005d6173_store( fn_005d6ef7_object* status, long value )
{
	status->fn_005d6ef7( value );
}

// The answer of the operation 0x005d5fb4 starts: collects the addresses of the firewall servers and
// starts the test of the first port.
// MATCH-ONLY: the casts reach the members and the callees on the classes they are claimed on.
// HYPOTHESIS: the entry's string at +0x1c is its name.
// FUNCTION: STARFLEETOP 0x005d6173
void fn_005d6617_owner::fn_005d6173( WONAPI::SmartPtr< WONAPI::AsyncOp > operation )
{
	tGuard guard( this );
	WONAPI::GetDirOp* reply = static_cast< WONAPI::GetDirOp* >( operation.get() );
	fn_005d6173_store( (fn_005d6ef7_object*)m_104, reply->field_30 );
	if( reply->field_30 == 0 )
	{
		for( std::list< fn_006e87b0_object* >::iterator i = reply->field_104.begin(); i != reply->field_104.end(); ++i )
		{
			fn_006e87b0_object* entry = *i;
			if( entry->m_08 == 'S' &&
				( (const fn_005d6fea_String*)( (const char*)entry + 0x1c ) )->fn_005d6fea( (const fn_005d6fea_String&)g_00c38930_Owner::g_00c38930 ) == 0 )
			{
				fn_006de3a0_owner* servers = (fn_006de3a0_owner*)reinterpret_cast< fn_005d4ee3_class* >( this )->field_020.m00;
				servers->fn_006de3a0( entry->fn_006e87b0() );
			}
		}
		fn_005d6258();
		fn_005d60f0();
	}
	else
	{
		nLog::error << g_008742f0 << nLog::report;
		fn_005d6173_store( &m_64, reply->field_30 );
	}
}

// Starts the operation that tests the current port against the firewall servers; its completion is
// field_01c.
// MATCH-ONLY: the casts: the members are placed on fn_005d4ee3_class, another view of this object.
// FUNCTION: STARFLEETOP 0x005d6258
void fn_005d6617_owner::fn_005d6258()
{
	fn_005d4ee3_class* logon = reinterpret_cast< fn_005d4ee3_class* >( this );
	tGuard guard( this );
	// MATCH-ONLY: the original's validate, spelled out with its __FILE__ and __LINE__.
	if( !( m_24 < m_28.size() ) )
	{
		nException::tValidationFailed failed(
			"fFirewallSuccessCount < fFirewallPortCheck.size()",	// m_24, m_28
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\WonLogon.cpp", 559 );
		failed.ReportException();
	}
	int port = m_28[ m_24 ];
	WONAPI::SmartPtr< WONAPI::DetectFirewallOp > operation( new WONAPI::DetectFirewallOp( logon->field_020.m00 ) );
	operation.get()->field_dc = port;
	operation.get()->field_e8 = true;
	operation.get()->field_20 = logon->field_01c.m00;
	operation.get()->field_e0 = 30;
	reinterpret_cast< tObject_006e3000_shared* >( operation.get() )->fn_006e08f0( 300000 );
}
