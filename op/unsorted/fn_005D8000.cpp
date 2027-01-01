// Unit:      unsorted/fn_005D8000.cpp
// Functions: 0x005d8845 to 0x005d8ff5, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <winsock2.h>
#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include "Common/MemberCallback.h"
#include "Common/Thread/Thread.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "Meta/WON/WONInterSwitchConnection.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tWONMemberCallback.h"
#include "Common/SmartPtr.h"

#include "Common/Log/LogStream.h"
#include "unsorted/WONAPI__QueueSocket.h"
#include "unsorted/fn_0057a4ab_Ostream.h"
#define FN_005D6A66_VALUE_INLINE	// MATCH-ONLY: 0x005d8afc expands the body
#include "unsorted/fn_005d6a66_value.h"
#include "unsorted/fn_005d8ab2_owner.h"
#include "unsorted/fn_005d8e6f_owner.h"
#include "unsorted/fn_006d0110_owner.h"
#include "unsorted/fn_0071e990_class.h"
#include "unsorted/tObject_006e3240.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release in 0x005d887a and 0x005d8940, so the compiler knew Leave cannot throw; here that takes
// the throw().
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
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// MATCH-ONLY: for 0x005d8afc. HYPOTHESIS: 0x005d6a66, inline in unsorted/fn_005d6a66_value.h, is the
// destructor of this counted pointer. The early return of 0x005d8afc calls it and the end of the
// function expands it.











template<> inline WONAPI::SmartPtr< WONAPI::AsyncOp >::~SmartPtr()
{
	reinterpret_cast< fn_005d6a66_value* >( this )->fn_005d6a66();
}

// The deleting destructor, emitted with the vftable that the constructor below stores.
// FUNCTION: STARFLEETOP 0x005d8326 ??_GSendMsgOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x005d8845
WONAPI::SendMsgOp::SendMsgOp( fn_0046de63_object* data, long param_2 ) :
	SendBytesOp( 0, param_2 ),
	field_64( reinterpret_cast< fn_0046de63_Object* >( data ) )
{
}

// HYPOTHESIS: in the two functions below WONAPI::WriteBuffer and tObject_006e3240 are one class
// under two names; the casts call the members where they are claimed. The socket's member
// 0x006d0110 is known only by its address, and so is its class.
// HYPOTHESIS: the bytes agree; not exact only because the evidence knows the shared body at
// 0x006e33f0, called here as the buffer's, under two library names.
// FUNCTION: STARFLEETOP 0x005d887a
void tWONInterSwitchConnection::fn_005d887a()
{
	WONAPI::WriteBuffer buffer( 4 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 2 );
	tOptex::tGuard guard( &field_108 );
	reinterpret_cast< fn_006d0110_owner* >( field_11c.get() )->fn_006d0110( reinterpret_cast< int >(
		new WONAPI::SendMsgOp( reinterpret_cast< fn_0046de63_object* >(
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570().get() ), 0 ) ), -1 );
}

// Asks the other switch for the connection.
// HYPOTHESIS: the bytes agree; not exact only because of the name of 0x006e33f0, as 0x005d887a.
// FUNCTION: STARFLEETOP 0x005d8940
void tWONInterSwitchConnection::fn_005d8940()
{
	WONAPI::WriteBuffer buffer( 4 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 1 );
	tOptex::tGuard guard( &field_108 );
	reinterpret_cast< fn_006d0110_owner* >( field_11c.get() )->fn_006d0110( reinterpret_cast< int >(
		new WONAPI::SendMsgOp( reinterpret_cast< fn_0046de63_object* >(
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570().get() ), 0 ) ), -1 );
	// MATCH-ONLY: the casts call operator<<( unsigned long ) on the class it is claimed on.
	(std::ostream&)( (fn_0057a4ab_Ostream&)nLog::debug ).fn_0057a4ab( static_cast< WONAPI::QueueSocket* >( field_11c.get() )->get_field_20() )
		<< ": SendConnectionRequest" << nLog::report;
}

// The SDK's template body, which the header leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{
}

// Opens the connection and starts the timer that asks for it every two seconds.
// MATCH-ONLY: the casts: the header keeps the timer and its callback as an unnamed class, and
// 0x005d8d1d is claimed with a long where the callback's type (vftable 0x007b4b9c) has an
// unsigned long.
// FUNCTION: STARFLEETOP 0x005d8a2d
void tWONInterSwitchConnection::fn_005d8a2d( int32 context )
{
	fn_005d7b4e();
	field_21ec = reinterpret_cast< fn_005d7d3e_object* >( new tHeartbeatTimer );
	field_21f0 = reinterpret_cast< fn_005d7d3e_object* >( new tMemberCallback< tWONInterSwitchConnection, unsigned long >( this,
		reinterpret_cast< void (tWONInterSwitchConnection::*)( unsigned long ) >( &tWONInterSwitchConnection::fn_005d8d1d ) ) );
	reinterpret_cast< tHeartbeatTimer* >( field_21ec )->StartTimer( 0, 2000,
		reinterpret_cast< tTimer::iTimerCallback* >( field_21f0 ), 0 );
}

// HYPOTHESIS: the argument's pointed-at class.
// FUNCTION: STARFLEETOP 0x005d8ab2
void fn_005d8ab2_owner::fn_005d8ab2( WONAPI::SmartPtr< WONAPI::AsyncOp > op )
{
	if( op.get()->field_30 == 0 )
	{
		tThreadPool::Instance()->QueueWorkItem( field_12c, 0 );
	}
}

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// The SDK's inline constructor, which the header only declares.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// The completion of the connection's closing: reports the error, closes the socket and takes the
// connection out of a list.
// HYPOTHESIS: field_21e8 points at the owner of that list (0x0071e990); 0x005d8e6f is the smart
// pointer's accessor, called on the class it is claimed on. The meaning of error 100015, which is
// not reported, is not known.
// FUNCTION: STARFLEETOP 0x005d8afc
void tWONInterSwitchConnection::fn_005d8afc( WONAPI::SmartPtr< WONAPI::AsyncOp > op )
{
	if( !field_170 )
	{
		return;
	}
	field_170 = false;
	if( op.get()->field_30 != 100015 )
	{
		if( op.get()->field_30 == WSAECONNRESET )
		{
			std::stringstream stream;
			stream << "Connection lost with switch " << field_0c;
			long error = op.get()->field_30;
			fn_00404e8a( nLog::warning, fn_005d8d47( stream.str(), error ) ) << nLog::report;
		}
		else
		{
			std::string prefix( "Close with error " );
			fn_00404e8a( nLog::error, fn_005d8d47( prefix, op.get()->field_30 ) ) << nLog::report;
		}
	}
	tOptex::tGuard guard( &field_108 );
	if( !field_130 )
	{
		reinterpret_cast< fn_006d03e0_object* >( field_11c.m00 )->vfunction2();
		typedef nSwitch::tInterSwitchConnection iBase;	// MATCH-ONLY: VC6 refuses the call with the namespace in it
		iBase::vfunction10();
	}
	field_11c = 0;
	guard.Leave();
	if( field_21e8.Get() )
	{
		reinterpret_cast< fn_0071e990_class* >( reinterpret_cast< fn_005d8e6f_owner& >( field_21e8 ).fn_005d8e6f() )->fn_0071e990( tSmartPtr< tRefCount >( this ) );
	}
	Release();
}

// FUNCTION: STARFLEETOP 0x005d8d1d
void tWONInterSwitchConnection::fn_005d8d1d( long param_1 )
{
	if( !field_1c4 )
	{
		fn_005d8940();
	}
	else
	{
		field_21ec->vfunction6();
	}
}

// HYPOTHESIS: the description of a lobby service error; its parameter's type is not known.
const char* fn_006e9b60( long error );

// FUNCTION: STARFLEETOP 0x005d8d47
std::string tWONInterSwitchConnection::fn_005d8d47( const std::string& prefix, long error )
{
	std::stringstream stream;
	fn_00404e8a( stream, prefix ) << "(" << error << ":" << fn_006e9b60( error ) << ")";
	return stream.str();
}

// HYPOTHESIS: the pointed-at class. The body is the template's in WONAPI__SocketOp.h.
// MATCH-ONLY: the explicit specialization gives the claim a definition in this unit.
// FUNCTION: STARFLEETOP 0x005d8e02
template<>
inline WONAPI::SmartPtr< WONAPI::SendMsgOp >::SmartPtr( WONAPI::SendMsgOp* value ) :
	m_value( value ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 ), value ) : 0 )
{
}

// MATCH-ONLY: the explicit instantiation makes this unit emit it.
template class WONAPI::SmartPtr< WONAPI::SendMsgOp >;

// The class is in unsorted/fn_005d8e6f_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005d8e6f_owner.h"







// FUNCTION: STARFLEETOP 0x005d8e6f
int fn_005d8e6f_owner::fn_005d8e6f()
{
	return m_0;
}

// HYPOTHESIS: the callback's call of its member, as 0x005d6f55; the name is not known.
// FUNCTION: STARFLEETOP 0x005d8e72
template<> void tWONMemberCallback< tWONInterSwitchConnection, WONAPI::SmartPtr< WONAPI::AsyncOp > >::fn_005d8e72( WONAPI::SmartPtr< WONAPI::AsyncOp > argument )
{
	( m_object->*m_method )( argument );
}

// MATCH-ONLY: serves 0x005d8ec8, the tInterlockedScalar<bool> deleting destructor; the
// explicit specialization gives the claim a destructor definition in this unit. It is inline, as
// the template's own is, so that every unit's copy is of one kind.
// FUNCTION: STARFLEETOP 0x005d8ec8
// FUNCTION: STARFLEETOP 0x005d8ee4
template<>
inline tInterlockedScalar< bool >::~tInterlockedScalar()
{
}

// MATCH-ONLY: the explicit instantiation makes this unit emit it.
template class tInterlockedScalar< bool >;

// MATCH-ONLY: the explicit instantiation makes this unit emit the constructor of 0x005d8ef2.
template class tInterlockedType< bool >;

// HYPOTHESIS: the pointed-at class is one with its tRefCount at offset 0; no caller shows which.
// FUNCTION: STARFLEETOP 0x005d8f63
template<> tRefCount* tSmartPtr< tRefCount >::operator=( tRefCount* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
		{
			fObject->Release();
		}
		if( pPtr )
		{
			fObject = pPtr;
			pPtr->AddRef();
			return fObject;
		}
		fObject = 0;
	}
	return fObject;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// HYPOTHESIS: arranges at exit the cleanup at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d8fd1
void fn_005d8fd1()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: arranges at exit the cleanup at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d8fdd
void fn_005d8fdd()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: arranges at exit the cleanup at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d8fe9
void fn_005d8fe9()
{
	atexit(fn_004bd431);
}

#define WONAPI_SERVEROP_DTOR_DECLARED
#define SERVERREQUESTOP_ON_SERVEROP
#include "unsorted/WONAPI__ServerOp.h"
#include "unsorted/fn_006d4b60_owner.h"

// FUNCTION: STARFLEETOP 0x005d9088
// FUNCTION: STARFLEETOP 0x005d8ff5
inline WONAPI::ServerRequestOp::~ServerRequestOp()
{
}

// MATCH-ONLY: makes VC6 emit the destructor of ServerRequestOp and its deleting form, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
void fn_emit_005d8ff5( WONAPI::ServerRequestOp* op ) { op->ServerRequestOp::~ServerRequestOp(); }
#pragma inline_depth()
