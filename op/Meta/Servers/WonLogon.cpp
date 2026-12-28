// Unit:      Meta/Servers/WonLogon.cpp
// Functions: 0x005d5a6d to 0x005d6258, 16 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "unsorted/WONAPI__AsyncOpWithTracker.h"
#include "unsorted/fn_005d479b_owner.h"
#include "unsorted/fn_005d4ee3_class.h"
#include "unsorted/fn_005d6617_owner.h"
#include "unsorted/fn_005da821_owner.h"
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
		char field_f0[ 0x128 - 0xf0 ];
	};
}

typedef char GetMOTDOp_size_is_0xc4[ sizeof( WONAPI::GetMOTDOp ) == 0xc4 ? 1 : -1 ];
typedef char GetDirOp_size_is_0x128[ sizeof( WONAPI::GetDirOp ) == 0x128 ? 1 : -1 ];

// HYPOTHESIS: the object GetMOTDOp is made with; its type is not known.
extern char g_00c38920[];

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
	WONAPI::SmartPtr< WONAPI::GetMOTDOp > operation( new WONAPI::GetMOTDOp( g_00c38920 ) );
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
