// Meta/WON/WONInterSwitchConnection.cpp

#include "Common/Thread/Thread.h"

#include "Meta/WON/WONInterSwitchConnection.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/WONAPI__QueueSocket.h"
#include "unsorted/fn_0045e63a_record.h"
#include "unsorted/fn_005d4ee3_class.h"

fn_005d4ee3_class *fn_005d5643();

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

// FUNCTION: STARFLEETOP 0x005d7bf0
WONAPI::RecvMsgOp* WONAPI::RecvMsgOp::fn_005d7bf0()
{
	return new RecvMsgOp( 0, field_4c.get() );
}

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

// FUNCTION: STARFLEETOP 0x005d80ce
bool tWONInterSwitchConnection::vfunction5()
{
	return field_170 ? false : true;
}

// FUNCTION: STARFLEETOP 0x005d825f
WONAPI::SendBytesOp::SendBytesOp( fn_0046de63_object* data, long param_2 ) :
	SocketOp( param_2 ),
	field_54( data ? reinterpret_cast< const void* >( data->m08 ) : 0, data ? data->m0c : 0 ),
	field_60( reinterpret_cast< fn_0046de63_Object* >( data ) )
{
	field_51 = true;
}

// FUNCTION: STARFLEETOP 0x005d82ed ??1SendBytesOp@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005d8342 ??1SendMsgOp@WONAPI@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the implicit destructors above (0x005d7c60,
// 0x005d7d05, 0x005d82ed and 0x005d8342), which no source line defines; not a function of the
// original.
void fn_emit_005d7c60( WONAPI::RecvMsgOp* recv, WONAPI::SendMsgOp* send )
{
	recv->RecvMsgOp::~RecvMsgOp();
	send->SendMsgOp::~SendMsgOp();
}
