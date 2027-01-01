// Unit:      unsorted/fn_006D0000.cpp
// Functions: 0x006d0110 to 0x006d0ed0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_VFTABLES_BY_ADDRESS	// MATCH-ONLY: see WONAPI__SocketOp.h
#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the destructor of basic_string is called, never emitted here
#include <windows.h>
#include <list>
#include <string>
#include <stdio.h>
#include <sys/utime.h>
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_RECVBYTESOP_DTOR_IMPLICIT	// MATCH-ONLY: 0x006d0760 is claimed by symbol
#define WONAPI_RECVMSGOP_MEMBERS
#define TREF_006E15B0_EXPANDED
#define WONAPI_SMALL_MEMBERS
#include "unsorted/WONAPI__SocketOp.h"
#define FN_006D0110_OWNER_MEMBERS
#include "unsorted/fn_006d0110_owner.h"
#include "unsorted/fn_006ced70_owner.h"
#include "unsorted/fn_006d3b10_tree.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006e0530_lock.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/tObject_006d2b30.h"
#include "unsorted/tObject_006e3000_shared.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/tWONMemberCallback.h"

#include "unsorted/WONAPI__ParamCompletion.h"
#include "unsorted/WONAPI__RecvCRMsgOp.h"
#include "unsorted/fn_006cdd30_owner.h"
#include "unsorted/fn_006cdf80_owner.h"
#include "unsorted/fn_006e3730_object.h"
#define WONAPI_QUEUESOCKET_POLYMORPHIC	// MATCH-ONLY: see WONAPI__QueueSocket.h
#include "unsorted/WONAPI__QueueSocket.h"




















































// HYPOTHESIS: called when the running operation ends; the arguments follow from the class above.
void fn_006cfc00( WONAPI::SmartPtr< WONAPI::AsyncOp > op, WONAPI::SmartPtr< WONAPI::RefCount > socket );

// MATCH-ONLY: the completion's argument, a SmartPtr< RefCount > taken by value: VC6 expands a
// function with such a parameter only when its class declares no copy constructor.
class fn_006d0270_argument
{
public:
	fn_006d0270_argument( WONAPI::RefCount* object )
	{
		::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 );
		m_00 = object;
	}
	~fn_006d0270_argument()
	{
		if( m_00 )
			reinterpret_cast< fn_0046de63_Object* >( m_00 )->fn_0046de63();
	}

	WONAPI::RefCount* m_00;
};

// MATCH-ONLY: ends the argument's reference inside the constructor, as the original does. It adds
// no member, and with novtable it stores no vftable of its own.
class __declspec(novtable) fn_006d0270_completion : public WONAPI::ParamCompletion< WONAPI::SmartPtr< WONAPI::AsyncOp >, WONAPI::SmartPtr< WONAPI::RefCount > >
{
public:
	fn_006d0270_completion( iHandler handler, fn_006d0270_argument object ) :
		WONAPI::ParamCompletion< WONAPI::SmartPtr< WONAPI::AsyncOp >, WONAPI::SmartPtr< WONAPI::RefCount > >( handler, reinterpret_cast< const WONAPI::SmartPtr< WONAPI::RefCount >& >( object ) )
	{
	}
};

#include "unsorted/fn_006e7f40_ref.h"









// MATCH-ONLY: reaches the operation's protected socket pointer.
class fn_006d0110_operation : public WONAPI::SocketOp
{
public:
	fn_0046de63_object*& socket() { return reinterpret_cast< fn_0046de63_object*& >( field_4c ); }
	fn_0046de63_object* completion() const { return field_20.get(); }
};

// HYPOTHESIS: the counted pointer to the running operation, with the inline members the original's
// registers show.
class fn_006d0270_ref : public fn_006e7f40_ref
{
public:
	fn_006d0110_operation* get() const { return reinterpret_cast< fn_006d0110_operation* >( mPtr ); }
	void assign( void* object ) { fn_006e7f40( reinterpret_cast< fn_006e0520_owner* >( object ) ); }
};

// HYPOTHESIS: the counted pointer the queue takes; the original expands its release.
class fn_006d0110_ref
{
public:
	fn_006d0110_ref( fn_006d0110_operation* object )
	{
		::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 );
		m_00 = object;
	}
	fn_006d0110_ref( const fn_006d0110_ref& other ) :
		m_00( other.m_00 ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( other.m_00 ) + 1 ), other.m_00 ) : 0 )
	{
	}
	~fn_006d0110_ref()
	{
		if( m_00 )
			release( reinterpret_cast< fn_0046de63_object* >( m_00 ) );
	}
	static void release( fn_0046de63_object* object )
	{
		if( ::InterlockedDecrement( &object->m04 ) <= 0 )
			delete reinterpret_cast< fn_0046de63_Object* >( object );
	}

	fn_006d0110_operation* m_00;
};

// MATCH-ONLY: one assignment of the original's counted pointer, which calls the release in the
// first place and expands it in the second.
inline void fn_006d0110_assign( fn_0046de63_object*& held, fn_0046de63_object* object )
{
	if( held != object )
	{
		if( held )
			reinterpret_cast< fn_0046de63_Object* >( held )->fn_0046de63();
		held = object ? ( ::InterlockedIncrement( &object->m04 ), object ) : 0;
	}
}

inline void fn_006d0110_assign_expanded( fn_0046de63_object*& held, fn_0046de63_object* object )
{
	if( held != object )
	{
		if( held )
			fn_006d0110_ref::release( held );
		held = object ? ( ::InterlockedIncrement( &object->m04 ), object ) : 0;
	}
}


// MATCH-ONLY: the library's push_back and insert, with the element's copy under its shared name
// (0x006d4130). The member pointer keeps _Buynode (0x006d2bc0) a call, as in the original.
class fn_006d0110_queue : public std::list< tCallback< long >* >
{
public:
	typedef _Nodeptr (std::list< tCallback< long >* >::*iBuynode)( _Nodeptr, _Nodeptr );

	void push( const fn_006d0110_ref& value ) { insert_ref( end(), value ); }
	iterator insert_ref( iterator _P, const fn_006d0110_ref& value )
	{
		iBuynode buynode = &fn_006d0110_queue::_Buynode;
		_Nodeptr _S = _P._Mynode();
		_Acc::_Prev( _S ) = ( this->*buynode )( _S, _Acc::_Prev( _S ) );
		_S = _Acc::_Prev( _S );
		_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
		fn_006d4130( (unsigned long*)&_Acc::_Value( _S ), (const unsigned long&)value );
		++_Size;
		return ( iterator( _S ) );
	}
};

// Queues an operation on the socket and starts it when nothing else runs.
// FUNCTION: STARFLEETOP 0x006d0110
void fn_006d0110_owner::fn_006d0110(int a1, int a2)
{
	fn_006e0530_lock lock( &field_08 );
	fn_006d0110_operation* op = reinterpret_cast< fn_006d0110_operation* >( a1 );
	fn_006d0110_assign( op->socket(), reinterpret_cast< fn_0046de63_object* >( this ) );
	reinterpret_cast< fn_006e0520_owner* >( op )->fn_006e0500( a2 );
	if( !op->field_20.m00 )
		fn_006d0110_assign_expanded( op->field_20.m00, field_4c );
	static_cast< fn_006d0110_queue& >( field_64 ).push( fn_006d0110_ref( op ) );
	fn_006d0270();
}

// Starts the first waiting operation unless one is running.
// FUNCTION: STARFLEETOP 0x006d0270
void fn_006d0110_owner::fn_006d0270()
{
	fn_006e0530_lock lock( &field_08 );
	if( reinterpret_cast< fn_006d0270_ref& >( field_60 ).get() )
		return;
	if( field_64.empty() )
		return;
	reinterpret_cast< fn_006d0270_ref& >( field_60 ).assign( field_64.front() );
	tObject_006d2b30& queue = reinterpret_cast< tObject_006d2b30& >( field_64 );
	queue.fn_006d2b30( queue.mList.begin() );
	field_50 = reinterpret_cast< fn_006d0270_ref& >( field_60 ).get()->completion();
	field_60->field_20 = reinterpret_cast< fn_0046de63_object* >(
		new fn_006d0270_completion( fn_006cfc00, reinterpret_cast< WONAPI::RefCount* >( this ) ) );
	reinterpret_cast< fn_006e7f40_ref& >( static_cast< fn_006d0110_operation* >( field_60 )->socket() ).fn_006e7f40(
		reinterpret_cast< fn_006e0520_owner* >( this ) );
	reinterpret_cast< tObject_006e3000_shared* >( field_60 )->fn_006e08f0(
		reinterpret_cast< tObject_006e3000_shared* >( field_60 )->m28 );
}

// MATCH-ONLY: the library's clear of the waiting operations, with the element's deleting destructor
// under its shared name (0x006e3730).
class fn_006d03e0_queue : public std::list< tCallback< long >* >
{
public:
	void clear_refs()
	{
		iterator _F = begin();
		iterator _L = end();
		while( _F != _L )
			erase_ref( _F++ );
	}
	void erase_ref( iterator _P )
	{
		_Nodeptr _S = _P._Mynode();
		_Acc::_Next( _Acc::_Prev( _S ) ) = _Acc::_Next( _S );
		_Acc::_Prev( _Acc::_Next( _S ) ) = _Acc::_Prev( _S );
		reinterpret_cast< fn_006e3730_object* >( &_Acc::_Value( _S ) )->fn_006e3730( 0 );
		_Freenode( _S );
		--_Size;
	}
};

// Ends the receive operation, the running one and every waiting one, and closes the socket.
// FUNCTION: STARFLEETOP 0x006d03e0
void WONAPI::QueueSocket::fn_006d03e0()
{
	fn_006e0530_lock lock( &field_08.field_00 );
	fn_006d0270_ref& receiving = reinterpret_cast< fn_006d0270_ref& >( field_5c );
	if( receiving.get() )
	{
		receiving.get()->field_20 = reinterpret_cast< fn_0046de63_object* >( field_54.get() );
		receiving.mPtr->fn_006e0520();
		receiving.assign( 0 );
	}
	fn_006d0270_ref& running = reinterpret_cast< fn_006d0270_ref& >( field_60 );
	if( running.get() )
	{
		running.get()->field_20 = reinterpret_cast< fn_0046de63_object* >( field_50.get() );
		running.mPtr->fn_006e0520();
		fn_006d0110_assign( reinterpret_cast< fn_0046de63_object*& >( field_60 ), 0 );
		fn_006d0110_assign( reinterpret_cast< fn_0046de63_object*& >( field_50 ), 0 );
	}
	fn_006d03e0_queue& waiting = reinterpret_cast< fn_006d03e0_queue& >( field_64 );
	for( fn_006d03e0_queue::iterator it = waiting.begin(); it != waiting.end(); ++it )
		reinterpret_cast< fn_006e0520_owner* >( *it )->fn_006e0520();
	waiting.clear_refs();
	AsyncSocket::fn_006ce960();
}

// Closes the socket and lets the four completions go.
// FUNCTION: STARFLEETOP 0x006d0500
void WONAPI::QueueSocket::fn_006d0500()
{
	fn_006e0530_lock lock( &field_08.field_00 );
	fn_006ce960();
	fn_006d0110_assign_expanded( reinterpret_cast< fn_0046de63_object*& >( field_4c ), 0 );
	fn_006d0110_assign_expanded( reinterpret_cast< fn_0046de63_object*& >( field_50 ), 0 );
	fn_006d0110_assign_expanded( reinterpret_cast< fn_0046de63_object*& >( field_54 ), 0 );
	fn_006d0110_assign_expanded( reinterpret_cast< fn_0046de63_object*& >( field_58 ), 0 );
}

// MATCH-ONLY: the original expands this constructor below; its out-of-line copy (0x005d7fc3) is
// claimed in Meta/WON/WONInterSwitchConnection.cpp.
inline WONAPI::SocketOp::SocketOp( long param_1 ) :
	field_3c( false ),
	field_4c( reinterpret_cast< fn_0046de63_Object* >( param_1 ) )
{	WONAPI_STORE_VFTABLE( g_007b4b48 );
	for( int i = 0; i < 3; i++ )
	{
		field_50[ i ] = false;
		field_40[ i ] = -1;
	}
}

// FUNCTION: STARFLEETOP 0x006d0600
WONAPI::RecvBytesOp::RecvBytesOp( long param_1, fn_0046de63_Object* param_2 ) :
	SocketOp( reinterpret_cast< long >( param_2 ) ),
	field_54( 0 )
{
	field_50[ 0 ] = true;
	field_6c[ 0 ] = param_1;
	field_6c[ 2 ] = 0;
	field_88[ 0 ] = 0;
	reinterpret_cast< long& >( field_88[ 4 ] ) = 0;
}

// FUNCTION: STARFLEETOP 0x006d06f0
WONAPI::RecvBytesOp* WONAPI::RecvBytesOp::fn_006d06f0()
{
	return new WONAPI::RecvBytesOp( field_6c[ 0 ], field_4c.get() );
}

// FUNCTION: STARFLEETOP 0x006d0760 ??_GRecvBytesOp@WONAPI@@UAEPAXI@Z

#include "unsorted/fn_006d0780_owner.h"
// The class is in the header above; empty lines keep the line numbers.









// Takes a reference on the new object in place of the old one.
// FUNCTION: STARFLEETOP 0x006d0780
void fn_006d0780_owner::fn_006d0780( fn_0046de63_object* object, long value )
{
	fn_006d0110_assign_expanded( field_90, object );
	field_94 = value;
}

int fn_0075a656( const char* name, struct _utimbuf* times );

// HYPOTHESIS: the counted pointer the operation holds.
class fn_006d0b00_ref
{
public:
	// HYPOTHESIS: from an object that is there; 0x006d0880 takes this reference with no test for null.
	fn_006d0b00_ref( fn_0046de63_object& object ) :
		m_00( ( ::InterlockedIncrement( &object.m04 ), &object ) )
	{
	}
	fn_006d0b00_ref( fn_0046de63_object* object ) :
		m_00( object ? ( ::InterlockedIncrement( &object->m04 ), object ) : 0 )
	{
	}
	~fn_006d0b00_ref()
	{
		if( m_00 )
			fn_006d0110_ref::release( m_00 );
	}

	fn_0046de63_object* m_00;
};

// HYPOTHESIS: only the slot and the member the bytes show. It declares no destructor: the
// original's stores no vftable.
namespace WONAPI { class RecvChunkOp : public WONAPI::AsyncOp
	{
	public:
		RecvChunkOp( fn_0046de63_object& receiver ) : field_3c( receiver ) {}
		void fn_006d0ad0();

		fn_006d0b00_ref field_3c;	// the receive operation it was made by
	};
}

// HYPOTHESIS: WONAPI::RecvBytesOp under a second name, with the members its functions show.
class fn_006d0b70_owner
{
public:
	long fn_006d0b70( long result );
	long fn_006d0bf0( long result );

	char field_00[ 0x54 ];
	tObject_006e3240 field_54;	// the bytes received so far
	tRef_006e15b0 field_68;	// the block they are handed out in
	unsigned long field_6c;	// the number of bytes to receive, or 0
	unsigned long field_70;	// the number received
	FILE* field_74;
	std::string field_78;
	bool field_88;	// adds to the file
	bool field_89;
	long field_8c;
	fn_0046de63_object* field_90;	// the completion of the RecvChunkOp
	unsigned long field_94;	// the bytes from one RecvChunkOp to the next
	unsigned long field_98;	// the bytes since the last one
};

// Opens the file when only its name is given, and starts to receive.
// FUNCTION: STARFLEETOP 0x006d07f0
int WONAPI::RecvBytesOp::fn_006d07f0()
{
	fn_006d0b70_owner* self = reinterpret_cast< fn_006d0b70_owner* >( this );
	self->field_70 = 0;
	self->field_98 = 0;
	self->field_89 = false;
	if( !self->field_74 && !self->field_78.empty() )
	{
		self->field_74 = fopen( self->field_78.c_str(), self->field_88 ? "a+b" : "wb" );
		if( !self->field_74 )
			return 0x186a7;
		self->field_89 = true;
	}
	if( self->field_6c > 0 && !self->field_74 )
		self->field_54.FUN_006e3320( self->field_6c );
	return fn_006d0880();
}

// HYPOTHESIS: inline members of the buffer in the original.
inline char* fn_data( const tObject_006e3240& buffer ) { return buffer.m10; }
inline unsigned long fn_length( const tObject_006e3240& buffer ) { return buffer.m0c; }
inline unsigned long fn_capacity( const tObject_006e3240& buffer ) { return buffer.m08; }
// HYPOTHESIS: an inline member of the operation in the original.
inline int fn_mode( const fn_006e0520_owner* op ) { return op->m2c; }

// Receives until the bytes asked for are there, the other side closes or the time is up.
// FUNCTION: STARFLEETOP 0x006d0880
int WONAPI::RecvBytesOp::fn_006d0880()
{
	fn_006d0b70_owner* self = reinterpret_cast< fn_006d0b70_owner* >( this );
	fn_006e0520_owner* op = reinterpret_cast< fn_006e0520_owner* >( this );
	char data[ 1024 ];
	for( ;; )
	{
		reinterpret_cast< fn_006cdf80_owner* >( field_4c.get() )->fn_006ce6a0( op->fn_006e0920() );
		int result;
		int received;
		{
			// HYPOTHESIS: a variable of its own; it shares its stack slot with the chunk below.
			int count = 0;
			if( self->field_6c > 0 && !self->field_74 )
			{
				result = reinterpret_cast< fn_006cdf80_owner* >( field_4c.get() )->fn_006ce800(
					fn_data( self->field_54 ) + fn_length( self->field_54 ),
					fn_capacity( self->field_54 ) - fn_length( self->field_54 ), &count );
				received = count;
				if( received > 0 )
					self->field_54.FUN_006e3390( received );
			}
			else
			{
				result = reinterpret_cast< fn_006cdf80_owner* >( field_4c.get() )->fn_006ce800( data, sizeof( data ), &count );
				received = count;
				if( received > 0 )
				{
					if( self->field_74 )
					{
						if( fwrite( data, 1, received, self->field_74 ) != received )
							return self->fn_006d0bf0( 0x186a8 );
					}
					else
						self->field_54.FUN_006e33b0( data, received );
				}
			}
		}
		self->field_70 += received;
		if( received > 0 && self->field_90 )
		{
			self->field_98 += received;
			if( self->field_98 > self->field_94 )
			{
				fn_006d0b00_ref chunk( reinterpret_cast< fn_0046de63_object* >(
					new WONAPI::RecvChunkOp( *reinterpret_cast< fn_0046de63_object* >( this ) ) ) );
				fn_006e0520_owner* chunkOp = reinterpret_cast< fn_006e0520_owner* >( chunk.m_00 );
				fn_006d0110_assign_expanded( reinterpret_cast< fn_0046de63_object*& >( chunkOp->m20 ), self->field_90 );
				chunkOp->fn_006e07f0( fn_mode( op ), 0 );
				self->field_98 %= self->field_94;
			}
		}
		if( ( self->field_6c == 0 && result == 0x186af ) || ( self->field_6c != 0 && self->field_70 == self->field_6c ) )
			return self->fn_006d0bf0( 0 );
		if( result == 0x186a1 )
		{
			if( op->fn_006e0920() == 0 )
				return 0x186a1;
		}
		else if( result != 0 )
			return result;
	}
}

// FUNCTION: STARFLEETOP 0x006d0ad0
void WONAPI::RecvChunkOp::fn_006d0ad0()
{
	reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0530( 0 );
}

// FUNCTION: STARFLEETOP 0x006d0ae0 ??_GRecvChunkOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d0b00 ??1RecvChunkOp@WONAPI@@UAE@XZ

// Closes the file and sets its times.
// FUNCTION: STARFLEETOP 0x006d0b70
long fn_006d0b70_owner::fn_006d0b70( long result )
{
	if( field_74 )
	{
		long status = field_89 && fclose( field_74 ) != 0 ? 0x186a8 : result;
		if( field_8c )
		{
			struct _utimbuf times;
			times.actime = field_8c;
			times.modtime = field_8c;
			fn_0075a656( field_78.c_str(), &times );
		}
		field_74 = 0;
		return status;
	}
	return result;
}

// Hands out the received bytes, or closes the file they went to.
// FUNCTION: STARFLEETOP 0x006d0bf0
long fn_006d0b70_owner::fn_006d0bf0( long result )
{
	if( !field_74 )
	{
		field_68 = field_54.FUN_006e3570();
		return result;
	}
	return fn_006d0b70( result );
}

// FUNCTION: STARFLEETOP 0x006d0cd0
long WONAPI::RecvBytesOp::fn_006d0cd0()
{
	fn_006d12c0();
	return reinterpret_cast< fn_006d0b70_owner* >( this )->fn_006d0b70( field_30 );
}

// MATCH-ONLY: reaches slot 4 of an operation's vftable.
class fn_006d0cf0_slots
{
public:
	virtual void fn_vfunction0();
	virtual void fn_vfunction1();
	virtual void fn_vfunction2();
	virtual void fn_vfunction3();
	virtual void fn_vfunction4();
};

// FUNCTION: STARFLEETOP 0x006d0cf0
void WONAPI::RecvCRMsgOp::fn_006d0cf0()
{
	reinterpret_cast< tObject_006e3240& >( field_54 ).FUN_006e3240();
	fn_006d0110_assign_expanded( reinterpret_cast< fn_0046de63_object*& >( field_68 ), 0 );
	reinterpret_cast< fn_006d0cf0_slots* >( this )->fn_vfunction4();
}

// Receives up to a CR LF and hands out what came before it.
// FUNCTION: STARFLEETOP 0x006d0d30
int WONAPI::RecvCRMsgOp::fn_006d0d30()
{
	fn_006e0520_owner* op = reinterpret_cast< fn_006e0520_owner* >( this );
	fn_006d0b70_owner* self = reinterpret_cast< fn_006d0b70_owner* >( this );	// the same members up to +0x68
	for( ;; )
	{
		reinterpret_cast< fn_006cdf80_owner* >( field_4c.get() )->fn_006ce6a0( op->fn_006e0920() );
		char character;
		int result = reinterpret_cast< fn_006cdf80_owner* >( field_4c.get() )->fn_006ce800( &character, 1, 0 );
		if( result == 0 )
		{
			self->field_54.FUN_006e33f0( character );
			if( character == '\n' && fn_length( self->field_54 ) >= 2 &&
				fn_data( self->field_54 )[ fn_length( self->field_54 ) - 2 ] == '\r' )
			{
				fn_data( self->field_54 )[ fn_length( self->field_54 ) - 2 ] = 0;
				self->field_54.FUN_006e3370( fn_length( self->field_54 ) - 1 );
				self->field_68 = self->field_54.FUN_006e3570();
				return 0;
			}
		}
		else if( result == 0x186a1 )
		{
			if( op->fn_006e0920() == 0 )
				return 0x186a1;
		}
		else
			return result;
	}
}

// MATCH-ONLY: the counted pointer 0x006ced70 returns,with its release expanded as in the original.
// The returned object's address is passed by hand: with the function's own return type VC6 makes a
// temporary and copies it.
class fn_006d0ed0_ref
{
public:
	typedef void ( fn_006ced70_owner::*iBytes )( fn_006d0ed0_ref* );

	fn_006d0ed0_ref( fn_006ced70_owner* op ) { ( op->*(iBytes)&fn_006ced70_owner::fn_006ced70 )( this ); }
	~fn_006d0ed0_ref()
	{
		if( m_00 )
			tRef_006e15b0::release( m_00 );
	}
	tObject_006e15b0* get() const { return m_00; }

	tObject_006e15b0* m_00;
};

// Reads the size of the message's length field and starts to receive that field.
// FUNCTION: STARFLEETOP 0x006d0e80
int WONAPI::RecvMsgOp::fn_006d0e80()
{
	field_a0 = 1;
	long size = static_cast< unsigned char >( reinterpret_cast< fn_006cdd30_owner* >( field_4c.get() )->fn_006cdd30() );
	field_6c[ 0 ] = size;
	if( size != 1 && size != 2 && size != 4 )
		return 0x186b2;
	int result = fn_006d07f0();
	if( result == 0 )
		return fn_006d0ed0();
	return result;
}

// Reads the length in front of a message and receives the rest of it.
// The two returns of a result share the release's tail: with the error returned from an else VC6
// keeps it with the first of them, as the original does.
// FUNCTION: STARFLEETOP 0x006d0ed0
int WONAPI::RecvMsgOp::fn_006d0ed0()
{
	field_a0 = 2;
	fn_006d0ed0_ref bytes( reinterpret_cast< fn_006ced70_owner* >( this ) );
	WONAPI::fn_006e16c0_object buffer( bytes.get() ? bytes.get()->m08 : 0, bytes.get() ? bytes.get()->m0c : 0 );
	fn_006e19b0_object& reader = reinterpret_cast< fn_006e19b0_object& >( buffer );
	unsigned long length;
	switch( reader.m08 )
	{
	case 1:
		length = static_cast< signed char >( reader.fn_006e19b0() );
		break;
	case 2:
		length = reader.fn_006e19c0();
		break;
	case 4:
		length = reader.fn_006e19d0();
		break;
	default:
		goto failed;	// MATCH-ONLY: a return of its own is not shared with the one below
	}
	if( length > reader.m08 && length < 0x3e800 )
	{
		field_a0 = 2;
		field_6c[ 0 ] = length - reader.m08;
		int result = fn_006d07f0();
		if( result == 0 )
			result = fn_006d1030();
		else
			return result;
		return result;
	}
failed:
	return 0x186b3;
}
