// Meta/WON/WONInterSwitchConnection.cpp

#include "Common/Thread/Thread.h"

#include "Meta/WON/WONInterSwitchConnection.h"
#include "unsorted/WONAPI__SocketOp.h"
// The class is in Meta/WON/WONInterSwitchConnection.h; empty lines keep the line numbers.


// FUNCTION: STARFLEETOP 0x005d7bf0
WONAPI::RecvMsgOp* WONAPI::RecvMsgOp::fn_005d7bf0()
{
	return new RecvMsgOp( 0, field_4c.get() );
}

// The implicit destructors of the socket operations, emitted by the helper at the end.
// FUNCTION: STARFLEETOP 0x005d7c60 ??1RecvMsgOp@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005d7c9c ??1RecvBytesOp@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005d7d05 ??1SocketOp@WONAPI@@UAE@XZ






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
