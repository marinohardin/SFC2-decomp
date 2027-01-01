// Meta/WON/WONInterSwitchConnection.cpp

#include <winsock2.h>
#include "unsorted/fn_00402fe2_sstream.h"
#include "Common/Thread/Thread.h"

#define WONAPI_SENDMSGOP_POINTER_DECLARED	// MATCH-ONLY: 0x005d8476 calls the constructor claimed at 0x005d8e02
#define FN_005D6A66_VALUE_INLINE	// MATCH-ONLY: 0x005d8476 expands the body
#define WONAPI_SOCKETOP_FN_005D800E	// MATCH-ONLY: this unit defines 0x005d800e
#include "Meta/WON/WONInterSwitchConnection.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/WONAPI__QueueSocket.h"
#include "unsorted/fn_0045e63a_record.h"
#include "unsorted/fn_005d4ee3_class.h"
#include "unsorted/fn_006d0110_owner.h"
#include "unsorted/fn_005d8ab2_owner.h"
#include "unsorted/fn_006cdd20_owner.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/tWONMemberCallback.h"
#include "Common/MemberCallback.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_005d6a66_value.h"
#include "unsorted/fn_005d8703_ptr.h"
#include "unsorted/fn_005d8e6f_owner.h"
#include "unsorted/fn_0071e990_class.h"

fn_005d4ee3_class *fn_005d5643();

// Defined in unsorted/fn_005D8000.cpp.
template<> tRefCount* tSmartPtr< tRefCount >::operator=( tRefCount* pPtr );

// MATCH-ONLY: for 0x005d8476. HYPOTHESIS: 0x005d6a66 is the destructor of this counted pointer, as in
// unsorted/fn_005D8000.cpp: the early return of 0x005d8476 calls it, the other two ways out expand it.
template<> inline WONAPI::SmartPtr< WONAPI::AsyncOp >::~SmartPtr()
{
	reinterpret_cast< fn_005d6a66_value* >( this )->fn_005d6a66();
}

// Defined in unsorted/fn_005D6000.cpp.
template<> tWONMemberCallback< tWONInterSwitchConnection, WONAPI::SmartPtr< WONAPI::AsyncOp > >::~tWONMemberCallback();

// The SDK's template bodies, which the headers leave to the units that instantiate them.
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The SDK's inline destructor, which Optex.h declares only; the calls go to the game's copy
// (0x004296c8). MATCH-ONLY: throw() keeps the unwind state that 0x005d7d3e does not store.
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

// MATCH-ONLY: leaves no code. Its calls below (field_d0's always gives false) take shares of VC6's
// inline budget, so that the tInterlockedType<bool> constructor of 0x005d77d2 stays a call for
// field_170, field_190 and field_1c4 and is expanded for the other two scalars, as in the original;
// what used that budget there is not recovered.
inline fn_0046de63_object* fn_005d77d2_budget( fn_0046de63_object* object )
{
	return object ? ( ::InterlockedIncrement( &object->m04 ), object ) : 0;
}

// FUNCTION: STARFLEETOP 0x005d77d2
tWONInterSwitchConnection::tWONInterSwitchConnection( const std::string& param_1 ) :
	field_d0( fn_005d77d2_budget( 0 ) != 0 ),
	field_d4( param_1 ),
	field_12c( NULL ),
	field_21ec( NULL ),
	field_21f0( NULL )
{
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_0045e63a_record serverInfo;
	bool result = fn_005d5643()->fn_005d5e44( param_1, &serverInfo );
	// MATCH-ONLY: validate( result ), written out for the original's file name and line.
	if( !(result) )
	{
		nException::tValidationFailed failed( "result", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\WON\\WONInterSwitchConnection.cpp", 71 );
		failed.ReportException();
	}
	// HYPOTHESIS: the record's member and this one are one class under two placeholder names.
	field_f4 = reinterpret_cast< const fn_006cf290_object& >( serverInfo.m_178 );
	field_e4 = serverInfo.m_168;
	field_11c = new WONAPI::QueueSocket( 0 );
	fn_005d7a18();
}

// Makes the completions of the socket's operations and gives the socket the one for its closing.
// MATCH-ONLY: 0x005d8ab2 is claimed on a placeholder class; the cast names it there.
// FUNCTION: STARFLEETOP 0x005d7a18
void tWONInterSwitchConnection::fn_005d7a18()
{
	typedef tWONMemberCallback< tWONInterSwitchConnection, WONAPI::SmartPtr< WONAPI::AsyncOp > > iCompletion;
	typedef void (tWONInterSwitchConnection::*iCompletionFunction)( WONAPI::SmartPtr< WONAPI::AsyncOp > );

	AddRef();
	if( field_120.m00 == NULL )
	{
		field_120 = reinterpret_cast< fn_0046de63_object* >( new iCompletion( this, fn_005d8476 ) );
	}
	if( field_124.m00 == NULL )
	{
		field_124 = reinterpret_cast< fn_0046de63_object* >( new iCompletion( this, fn_005d8afc ) );
	}
	if( field_128.m00 == NULL )
	{
		field_128 = reinterpret_cast< fn_0046de63_object* >( new iCompletion( this,
			reinterpret_cast< iCompletionFunction >( &fn_005d8ab2_owner::fn_005d8ab2 ) ) );
	}
	if( field_12c == NULL )
	{
		field_12c = new tMemberCallback< tWONInterSwitchConnection, int32 >( this, fn_005d8a2d );
	}
	tOptex::tGuard guard( &field_108 );
	// MATCH-ONLY: the test against NULL leaves no code; without it VC6 keeps the member's address for
	// this load. The original's source for it, perhaps a conversion, is not known.
	static_cast< WONAPI::QueueSocket* >( field_11c.m00 )->fn_006cfb50( field_124.m00 ? field_124.m00 : NULL );
	// HYPOTHESIS: the socket's own member; its class is known only by this address.
	reinterpret_cast< fn_006cdd20_owner* >( field_11c.m00 )->fn_006cdd20( 4 );
}

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// unsorted/tClientCharacter.cpp. VC6 compiles this copy right after 0x005d7a18, the first function
// to use the guard, and from then on knows that Leave cannot throw: the functions below set no
// unwind state before the guard's release, and 0x005d7a18 does.
inline void tOptex::Leave()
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

// Marks the connection open and starts receiving.
// FUNCTION: STARFLEETOP 0x005d7b4e
void tWONInterSwitchConnection::fn_005d7b4e()
{
	field_170 = true;
	tOptex::tGuard guard( &field_108 );
	static_cast< WONAPI::QueueSocket* >( field_11c.m00 )->fn_006cfee0( new WONAPI::RecvMsgOp( 0, 0 ) );
	static_cast< WONAPI::QueueSocket* >( field_11c.m00 )->fn_006cfaa0( field_120.m00 );
}

// FUNCTION: STARFLEETOP 0x005d7bf0
WONAPI::RecvMsgOp* WONAPI::RecvMsgOp::fn_005d7bf0()
{
	return new RecvMsgOp( 0, field_4c.get() );
}

// FUNCTION: STARFLEETOP 0x005d7c44 ??_GRecvMsgOp@WONAPI@@UAEPAXI@Z

// The implicit destructors of the socket operations, emitted by the helper at the end.
// FUNCTION: STARFLEETOP 0x005d7c60 ??1RecvMsgOp@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005d7c9c ??1RecvBytesOp@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005d7d05 ??1SocketOp@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005d7d3e
tWONInterSwitchConnection::~tWONInterSwitchConnection()
{
	if( field_21ec )
	{
		field_21ec->vfunction6();
		delete field_21ec;
	}
	delete field_12c;
	delete field_21f0;
}

// FUNCTION: STARFLEETOP 0x005d7ec8
bool tWONInterSwitchConnection::vfunction3()
{
	return field_190 ? true : false;
}

// Opens the connection to the other switch. The check's text calls +0x11c fSocket and +0x170 fOpen.
// FUNCTION: STARFLEETOP 0x005d7ed9
void tWONInterSwitchConnection::vfunction7()
{
	tOptex::tGuard guard( &field_108 );
	// MATCH-ONLY: validate(), written out for the original's file name, line and member names.
	if( !(field_11c.m00 && field_170 == false) )
	{
		nException::tValidationFailed failed( "fSocket.get() && fOpen == false", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\WON\\WONInterSwitchConnection.cpp", 207 );
		failed.ReportException();
	}
	field_150 = true;
	WONAPI::ConnectOp* op = new WONAPI::ConnectOp( field_f4, 0 );
	op->field_20 = field_128.m00;
	// HYPOTHESIS: the socket's own member; its class is known only by this address.
	reinterpret_cast< fn_006d0110_owner* >( field_11c.m00 )->fn_006d0110( reinterpret_cast< int >( op ), -1 );
}

// HYPOTHESIS: the argument is the address of a counted object, passed as a long.
// FUNCTION: STARFLEETOP 0x005d7fc3
WONAPI::SocketOp::SocketOp( long param_1 ) :
	field_3c( false ),
	field_4c( reinterpret_cast< fn_0046de63_Object* >( param_1 ) )
{
	for( int i = 0; i < 3; i++ )
	{
		field_50[ i ] = false;
		field_40[ i ] = -1;
	}
}

// HYPOTHESIS: the operation seen through its vftable, of which only slot 4 is called here; what
// the slots are is not known.
class fn_005d800e_view
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
};

// FUNCTION: STARFLEETOP 0x005d800e
void WONAPI::SocketOp::fn_005d800e()
{
	reinterpret_cast< fn_005d800e_view* >( this )->vfunction5();
}

// FUNCTION: STARFLEETOP 0x005d8013 ??_GSocketOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x005d802f ??_GConnectOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x005d804b
void tWONInterSwitchConnection::vfunction4()
{
	if( field_170 && !field_130 )
	{
		field_130 = true;
		tOptex::tGuard guard( &field_108 );
		reinterpret_cast< fn_006d03e0_object* >( field_11c.m00 )->vfunction2();
		guard.Leave();
		field_170 = false;
	}
}

// FUNCTION: STARFLEETOP 0x005d80ce
bool tWONInterSwitchConnection::vfunction5()
{
	return field_170 ? false : true;
}

// Sends the bytes to the other switch, in messages of at most 0x7fff bytes behind a byte 0.
// MATCH-ONLY: the casts call the members where they are claimed, as in 0x005d870f.
// FUNCTION: STARFLEETOP 0x005d80e1
void tWONInterSwitchConnection::vfunction14( int32u size, const byte* data )
{
	if( field_170 )
	{
		while( static_cast< int32 >( size ) > 0 )
		{
			int32u count = size;
			if( count > 0x7fff )
			{
				count = 0x7fff;
			}
			WONAPI::WriteBuffer buffer( 4 );
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 0 );
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( data, count );
			tOptex::tGuard guard( &field_108 );
			if( field_11c.m00 )
			{
				// HYPOTHESIS: the socket's own member; its class is known only by this address.
				reinterpret_cast< fn_006d0110_owner* >( field_11c.m00 )->fn_006d0110( reinterpret_cast< int >(
					new WONAPI::SendMsgOp( reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570().get(), 0 ) ), -1 );
			}
			guard.Leave();
			size -= count;
			data += count;
		}
	}
	else
	{
		nLog::warning << "Tried to send a packet to Switch " << field_0c << " but the socket is closed" << nLog::report;
	}
}

// FUNCTION: STARFLEETOP 0x005d825f
WONAPI::SendBytesOp::SendBytesOp( fn_0046de63_object* data, long param_2 ) :
	SocketOp( param_2 ),
	field_54( data ? reinterpret_cast< const void* >( data->m08 ) : 0, data ? data->m0c : 0 ),
	field_60( reinterpret_cast< fn_0046de63_Object* >( data ) )
{
	field_50[ 1 ] = true;
}

// FUNCTION: STARFLEETOP 0x005d82d1 ??_GSendBytesOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x005d82ed ??1SendBytesOp@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005d8342 ??1SendMsgOp@WONAPI@@UAE@XZ

// The address of the other switch, as dotted text.
// FUNCTION: STARFLEETOP 0x005d837b
std::string tWONInterSwitchConnection::vfunction9()
{
	sockaddr_in address;
	int size = sizeof( address );
	SOCKET socket = static_cast< WONAPI::QueueSocket* >( field_11c.m00 )->field_20;
	int result = ::getpeername( socket, reinterpret_cast< sockaddr* >( &address ), &size );
	// MATCH-ONLY: validate( result == 0 ), written out for the original's file name and line.
	if( !(result == 0) )
	{
		nException::tValidationFailed failed( "result == 0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\WON\\WONInterSwitchConnection.cpp", 343 );
		failed.ReportException();
	}
	std::stringstream stream;
	stream << (int32u)address.sin_addr.S_un.S_un_b.s_b1 << "."
		   << (int32u)address.sin_addr.S_un.S_un_b.s_b2 << "."
		   << (int32u)address.sin_addr.S_un.S_un_b.s_b3 << "."
		   << (int32u)address.sin_addr.S_un.S_un_b.s_b4;
	return stream.str();
}

// The completion of a receive: the message's first byte says what it is.
// HYPOTHESIS: field_21e8 is what the check's text calls fpSwitchServer, and field_d0 marks the
// connection of a watchdog, which takes only pings.
// MATCH-ONLY: the casts reach the callees on the classes they are claimed on; the operation is a
// receive, but the pointer's constructor is the copy claimed for a send (0x005d8e02).
// FUNCTION: STARFLEETOP 0x005d8476
void tWONInterSwitchConnection::fn_005d8476( WONAPI::SmartPtr< WONAPI::AsyncOp > op )
{
	if( op.get()->field_30 != 0 || !field_170 )
	{
		return;
	}
	WONAPI::SmartPtr< WONAPI::SendMsgOp > receive( reinterpret_cast< WONAPI::SendMsgOp* >( op.get() ) );
	WONAPI::SmartPtr< fn_0046de63_Object > data( reinterpret_cast< WONAPI::RecvMsgOp* >( receive.get() )->fn_005d86d8() );
	fn_0046de63_object* bytes = reinterpret_cast< fn_0046de63_object* >( data.get() );
	WONAPI::fn_006e16c0_object buffer( bytes ? reinterpret_cast< const void* >( bytes->m08 ) : 0, bytes ? bytes->m0c : 0 );
	fn_006e19b0_object& message = reinterpret_cast< fn_006e19b0_object& >( buffer );
	char type = message.fn_006e19b0();
	if( field_d0 && type != 3 )
	{
		nLog::error << "A Watchdog connection receved a switch message" << nLog::report;
		return;
	}
	switch( type )
	{
	case 0:
		{
			const byte* rest = reinterpret_cast< const byte* >( message.m04 + message.m00 );
			int32u size = message.m08 - message.m00;
			vfunction11( size, rest );
		}
		break;
	case 1:
		{
			tOptex::tGuard guard( &field_1b0 );
			if( !field_1c4 )
			{
				field_1c4 = true;
				field_190 = true;
				// MATCH-ONLY: validate( fpSwitchServer.IsValid() ), written out for the original's
				// file name, line and member name.
				if( !(field_21e8.Get() != NULL) )
				{
					nException::tValidationFailed failed( "fpSwitchServer.IsValid()", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\WON\\WONInterSwitchConnection.cpp", 410 );
					failed.ReportException();
				}
				reinterpret_cast< fn_0071e990_class* >( reinterpret_cast< fn_005d8e6f_owner& >( field_21e8 ).fn_005d8e6f() )->fn_0071e8a0( tSmartPtr< tRefCount >( this ) );
				field_21e8 = static_cast< tRefCount* >( NULL );
				fn_005d887a();
			}
		}
		break;
	case 2:
		field_1c4 = true;
		field_190 = true;
		break;
	case 3:
		fn_005d870f( &message );
		break;
	default:
		{
			// MATCH-ONLY: validate( false ), written out for the original's file name and line.
			nException::tValidationFailed failed( "false", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\WON\\WONInterSwitchConnection.cpp", 446 );
			failed.ReportException();
		}
		break;
	}
	// MATCH-ONLY: no code; takes the shares of VC6's inline budget that leave the early return's
	// destructor a call, as in the original.
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
	fn_005d77d2_budget( 0 );
}

// FUNCTION: STARFLEETOP 0x005d86d8
WONAPI::SmartPtr< fn_0046de63_Object > WONAPI::RecvMsgOp::fn_005d86d8()
{
	return field_9c.get();
}

// The destructor of the smart pointer nSwitch::tSwitch::fn_00714190 returns.
// FUNCTION: STARFLEETOP 0x005d8703
fn_005d8703_ptr::~fn_005d8703_ptr()
{
}

// Answers a ping with the number it carried. The check's text names pingType.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names; the casts
// call the members where they are claimed.
// HYPOTHESIS: the bytes agree; not exact only because the evidence knows the shared body at
// 0x006e33f0, called here as the buffer's, under two library names.
// FUNCTION: STARFLEETOP 0x005d870f
void tWONInterSwitchConnection::fn_005d870f( fn_006e19b0_object* message )
{
	unsigned char pingType[ 2 ];
	pingType[ 0 ] = message->fn_006e19b0();
	pingType[ 1 ] = message->fn_006e19b0();
	// MATCH-ONLY: validate(), written out for the original's file name and line.
	if( !(pingType[ 0 ] == 1 && pingType[ 1 ] == 5) )
	{
		nException::tValidationFailed failed( "pingType[0] == 1 && pingType[1] == 5", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\WON\\WONInterSwitchConnection.cpp", 462 );
		failed.ReportException();
	}
	unsigned long number = message->fn_006e19d0();
	WONAPI::WriteBuffer buffer( 4 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 3 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 1 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 6 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3430( number );
	tOptex::tGuard guard( &field_108 );
	// HYPOTHESIS: the socket's own member; its class is known only by this address.
	reinterpret_cast< fn_006d0110_owner* >( field_11c.get() )->fn_006d0110( reinterpret_cast< int >(
		new WONAPI::SendMsgOp( reinterpret_cast< fn_0046de63_object* >(
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570().get() ), 0 ) ), -1 );
}

// MATCH-ONLY: exists only to make this unit emit the implicit destructors above (0x005d7c60,
// 0x005d7d05, 0x005d82ed and 0x005d8342), which no source line defines; not a function of the
// original.
void fn_emit_005d7c60( WONAPI::RecvMsgOp* recv, WONAPI::SendMsgOp* send )
{
	recv->RecvMsgOp::~RecvMsgOp();
	send->SendMsgOp::~SendMsgOp();
}
