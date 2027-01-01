//	WONAPI__SocketOp.h
//
//	The socket operations of the lobby service. Names and bases from the exe's RTTI; the members
//	are only what the destructors read.
//
#if !defined( WONAPI__SocketOp_h )
#define WONAPI__SocketOp_h

#include <string>
#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_005d913f_object.h"
#include "unsorted/fn_005d91cc_object.h"
#include "unsorted/fn_006cf290_object.h"

// Name from the exe's RTTI (WONAPI::SmartPtr<WONAPI::AsyncOp> is an argument of a template there).
// HYPOTHESIS: the member's name, and that the destructors below release through this template.
namespace WONAPI { template< class T > class SmartPtr
	{
	public:
		SmartPtr() : m_value( 0 ) {}
		// HYPOTHESIS: the object's count is the dword at +4.
		SmartPtr( T* value ) :
			m_value( value ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 ), value ) : 0 )
		{
		}
		// HYPOTHESIS: a copy takes its own reference, as 0x005d6f55's by-value argument does.
		SmartPtr( const SmartPtr& other ) :
			m_value( other.m_value ?
				( ::InterlockedIncrement( reinterpret_cast< LONG* >( other.m_value ) + 1 ), other.m_value ) : 0 )
		{
		}
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS )
		// HYPOTHESIS: from an object that is there; 0x006cff90 takes a reference with no test for null.
		explicit SmartPtr( T& object ) :
			m_value( ( ::InterlockedIncrement( reinterpret_cast< LONG* >( &object ) + 1 ), &object ) )
		{
		}
#endif
		T* get() const { return m_value; }
#if defined( WONAPI_SMARTPTR_RELEASE_EXPANDED )	// MATCH-ONLY: 0x006e1490 and 0x006e1520 expand the release
		~SmartPtr()
		{
			if( m_value )
			{
				fn_0046de63_Object* value = reinterpret_cast< fn_0046de63_Object* >( m_value );
				if( ::InterlockedDecrement( reinterpret_cast< LONG* >( value ) + 1 ) <= 0 )
					delete value;
			}
		}
#elif defined( WONAPI_SOCKETOP_DTOR_EXPANDED )	// MATCH-ONLY: the body of 0x0046de63, expanded in 0x006cfc00
		~SmartPtr()
		{
			if( m_value )
				fn_release( reinterpret_cast< fn_0046de63_Object* >( m_value ) );
		}
		static void fn_release( fn_0046de63_Object* object )
		{
			if( ::InterlockedDecrement( reinterpret_cast< LONG* >( object ) + 1 ) <= 0 )
				delete object;
		}
#else
		~SmartPtr()
		{
			if( m_value )
#ifdef FN_0046DE63_CALLED	// MATCH-ONLY: for unsorted/fn_006D2000.cpp: the const one is expanded, the other called
				reinterpret_cast< const fn_0046de63_Object* >( m_value )->fn_0046de63();
#else
				reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63();
#endif
		}
#endif

	private:
		T* m_value;
	};
}

#ifdef WONAPI_ASYNCOP_MEMBERS	// MATCH-ONLY: for the unit of the constructor, which needs the base and members
#ifndef WONAPI_REFCOUNT_COUNT
#define WONAPI_REFCOUNT_COUNT
#endif
#include "unsorted/tWONMemberCallback.h"
#include "unsorted/fn_006e0aa0_section.h"
#endif

// The exe's RTTI gives it the base WONAPI::RefCount.
// MATCH-ONLY: only the unit of the constructor sees that base. For the others the count is in the
// unnamed bytes: a base, even an empty one, swaps two reloads in 0x005d6617.
#ifdef WONAPI_ASYNCOP_MEMBERS
#define AsyncOp AsyncOp : public WONAPI::RefCount
#endif
namespace WONAPI { class AsyncOp {
#undef AsyncOp
	public:
		AsyncOp();	// 0x006e03d0
		virtual ~AsyncOp();	// 0x006e0440

	private:
#ifdef WONAPI_ASYNCOP_MEMBERS
		fn_006e0aa0_section field_08;
#else
		char field_04[ 0x20 - 0x04 ];
#endif

	public:
		// HYPOTHESIS: 0x005d7ed9 assigns it the connection's member at +0x128 through 0x005d91cc.
#ifdef WONAPI_ASYNCOP_MEMBERS
		fn_006e0440_ref field_20;
#else
		fn_005d91cc_object field_20;
#endif

	private:
#ifdef WONAPI_ASYNCOP_MEMBERS
		// HYPOTHESIS: the types and meaning; the constructor stores these values.
		unsigned long field_24;
		unsigned long field_28;
		long field_2c;
#else
		char field_24[ 0x30 - 0x24 ];
#endif

	public:
		// HYPOTHESIS: the dword 0x005d8ab2 tests before it queues its work item; type and meaning
		// are not known.
		long field_30;

	private:
#ifdef WONAPI_ASYNCOP_MEMBERS
		bool field_34;
		// HYPOTHESIS: a counted pointer; the constructor zeroes it.
		fn_006e0440_ref field_38;
#else
		char field_34[ 0x3c - 0x34 ];
#endif
	};
}

// HYPOTHESIS: the buffer at +0x54 of a receive operation. Its members are those of tObject_006e3240
// (tObject_006e3240.h), the name under which the other members of this class are claimed.
namespace WONAPI { class WriteBuffer
	{
	public:
		// HYPOTHESIS: the parameter's type; its callers pass 4, the size of the length in front.
		WriteBuffer( unsigned char param_1 );	// 0x006e3280
#ifdef THREAD_NO_STEPS_OR_STACK_WORK	// MATCH-ONLY: set by fn_005D6000.cpp; virtual swaps two reloads in 0x005d6617
		~WriteBuffer();
#else
		virtual ~WriteBuffer();	// 0x006e32d0
#endif

#ifdef WONAPI_WRITEBUFFER_MEMBERS	// MATCH-ONLY: set by fn_006E3000.cpp, which defines the two above
		unsigned char m04;
		unsigned long m08;
		unsigned long m0c;
		char* m10;
#else
	private:
		char field_04[ 0x10 ];
#endif
	};
}


// HYPOTHESIS: the 12 bytes at +0x54 of a send operation, built over the data by 0x006e16c0.
namespace WONAPI { class fn_006e16c0_object
	{
	public:
		fn_006e16c0_object( const void* data, long size );

	private:
		long field_00[ 3 ];
	};
}

#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS )
// MATCH-ONLY: set by unsorted/fn_006CE000.cpp alone. The library's own code expands the operations'
// constructors and calls those of their counted pointers; the game's code (0x005d7fc3, 0x005d825f)
// does the reverse.
// HYPOTHESIS: the counted pointer to the socket that 0x006dc760 builds; its class is not known.
namespace WONAPI { class fn_006dc760_object
	{
	public:
#ifdef WONAPI_SOCKETOP_DTOR_EXPANDED	// MATCH-ONLY: the body of 0x006dc760, expanded in 0x006cf0e0
		fn_006dc760_object( fn_0046de63_Object* value ) :
			m_value( value ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 ), value ) : 0 )
		{
		}
		fn_0046de63_Object* get() const { return m_value; }
#else
		fn_006dc760_object( fn_0046de63_Object* value );	// 0x006dc760
#endif
		~fn_006dc760_object()
		{
#ifdef WONAPI_SOCKETOP_DTOR_EXPANDED	// MATCH-ONLY: the body of 0x0046de63, expanded in 0x006cf1c0
			if( m_value )
				fn_release( m_value );
#else
			if( m_value )
				m_value->fn_0046de63();
#endif
		}
#ifdef WONAPI_SOCKETOP_DTOR_EXPANDED
		static void fn_release( fn_0046de63_Object* object )
		{
			if( ::InterlockedDecrement( reinterpret_cast< LONG* >( object ) + 1 ) <= 0 )
				delete object;
		}
#endif

	private:
		fn_0046de63_Object* m_value;
	};
}

#endif

// MATCH-ONLY: WONAPI_SENDMSGOP_POINTER_DECLARED is set by Meta/WON/WONInterSwitchConnection.cpp alone:
// 0x005d8476 calls the constructor.
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS ) || defined( WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR ) || defined( WONAPI_SENDMSGOP_POINTER_DECLARED )
// The template's constructor for this class, without its body: VC6 emits a copy of the claimed
// function when only the member is specialized. 0x006df3b0 calls it for the first of its two pointers
// and expands the template's own for the second.
namespace WONAPI { class SendMsgOp; }
#endif

// MATCH-ONLY: WONAPI_SENDMSGOP_INLINE_POINTER is set by unsorted/fn_006DA000.cpp alone: 0x006daf10
// expands the constructor for both pointers.
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS ) || ( defined( WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR ) && !defined( WONAPI_SENDMSGOP_INLINE_POINTER ) ) || defined( WONAPI_SENDMSGOP_POINTER_DECLARED )
namespace WONAPI { template<> class SmartPtr< SendMsgOp >
	{
	public:
		SmartPtr( SendMsgOp* value );	// 0x005d8e02
#if defined( WONAPI_SENDMSGOP_POINTER_DECLARED )
		SendMsgOp* get() const { return m_value; }
#endif
		~SmartPtr()
		{
			if( m_value )
				reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63();
		}

	private:
		SendMsgOp* m_value;
	};
}

#endif

#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS )
// The reference the receive operations hand out: the library's code expands the release in its
// destructor.
namespace WONAPI { template<> class SmartPtr< fn_0046de63_Object >
	{
	public:
		SmartPtr() : m_value( 0 ) {}
		SmartPtr( fn_0046de63_Object* value ) :
			m_value( value ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 ), value ) : 0 )
		{
		}
		SmartPtr( const SmartPtr& other ) :
			m_value( other.m_value ?
				( ::InterlockedIncrement( reinterpret_cast< LONG* >( other.m_value ) + 1 ), other.m_value ) : 0 )
		{
		}
		fn_0046de63_Object* get() const { return m_value; }
		~SmartPtr()
		{
			if( m_value )
				fn_release( m_value );
		}
		// MATCH-ONLY: the body of 0x0046de63, which is claimed in another unit, for the places that
		// expand it.
		static void fn_release( fn_0046de63_Object* object )
		{
			if( ::InterlockedDecrement( reinterpret_cast< LONG* >( object ) + 1 ) <= 0 )
				delete object;
		}

	private:
		fn_0046de63_Object* m_value;
	};
}
#endif

// MATCH-ONLY: unused; with three declarations fewer above this point VC6 swaps two reloads in
// 0x005d6617.
typedef char fn_005d6617_pad1;
typedef char fn_005d6617_pad2;
typedef char fn_005d6617_pad3;

// MATCH-ONLY: the vftables of the operations below by address, stored by the constructors' own statements: a
// unit that expands these constructors otherwise emits the vftables, and with them a speed-built copy of the
// claimed deleting destructors 0x005d8013, 0x005d82d1, 0x005d8326 and 0x005d7c44.
#ifdef WONAPI_VFTABLES_BY_ADDRESS
extern const void* const g_007b4b48[];
extern const void* const g_007b4b80[];
extern const void* const g_007b4b64[];
extern const void* const g_007b4b04[];
namespace WONAPI { class __declspec( novtable ) SocketOp; class __declspec( novtable ) SendBytesOp; }
namespace WONAPI { class __declspec( novtable ) SendMsgOp; class __declspec( novtable ) RecvMsgOp; }
#define WONAPI_STORE_VFTABLE( address ) *reinterpret_cast< const void* const** >( this ) = address
#else
#define WONAPI_STORE_VFTABLE( address )
#endif

// The classes below declare no destructor: the original's store no vftable.
// HYPOTHESIS: what each smart pointer points at.
// 0x005d7d05 is SocketOp's: SendBytesOp's destructor calls it, and SocketOp is SendBytesOp's base
// in the RTTI. ConnectOp derives from SocketOp too.
namespace WONAPI { class SocketOp : public WONAPI::AsyncOp
	{
	public:
		SocketOp( long param_1 );	// 0x005d7fc3
#ifdef WONAPI_SMALL_MEMBERS	// MATCH-ONLY: set by unsorted/fn_006D0000.cpp alone
		void fn_006d12c0();
#endif
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS )
		SocketOp( fn_0046de63_Object* socket ) :
			field_3c( false ),
			field_4c( socket )
		{
			WONAPI_STORE_VFTABLE( g_007b4b48 );
			for( int i = 0; i < 3; i++ )
			{
				field_50[ i ] = false;
				field_40[ i ] = -1;
			}
		}

		// HYPOTHESIS: 0x006cff90 sets the operation's socket itself.
		friend class QueueSocket;
#endif
#ifdef WONAPI_CONNECTOP_INLINE_SOCKETOP
		// MATCH-ONLY: the body of 0x005d7fc3 as an overload, for a unit that expands it in ConnectOp's
		// constructor and calls it in SendBytesOp's.
		SocketOp( fn_0046de63_Object* socket ) :
			field_3c( false ),
			field_4c( socket )
		{
			WONAPI_STORE_VFTABLE( g_007b4b48 );
			for( int i = 0; i < 3; i++ )
			{
				field_50[ i ] = false;
				field_40[ i ] = -1;
			}
		}
#endif
		// MATCH-ONLY: declared, so that the library's units call the implicit destructor claimed in
		// Meta/WON/WONInterSwitchConnection.cpp and emit no copy of their own.
// MATCH-ONLY: WONAPI_SOCKETOP_DTOR_EXPANDED is set by unsorted/fn_006CF000.cpp, whose 0x006cf1c0
// expands this destructor, and by unsorted/fn_006D4000.cpp for the counted pointer's.
#if ( defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS ) && !defined( WONAPI_SOCKETOP_DTOR_EXPANDED ) ) || defined( WONAPI_SOCKETOP_DTOR_DECLARED )
		virtual ~SocketOp();	// 0x005d7d05
#endif
#ifdef WONAPI_SOCKETOP_FN_005D800E	// MATCH-ONLY: declared only for the unit that defines it
		void fn_005d800e();
#endif

#ifdef WONAPI_SOCKETOP_SMALL_MEMBERS	// MATCH-ONLY: set by the units that claim them
		void fn_006d1270();	// HYPOTHESIS: a slot of the vftable
		void fn_006d12c0();	// HYPOTHESIS: a slot of the vftable
#endif

	protected:
		// HYPOTHESIS: the types and meaning of the members; only the constructor's stores are known.
		bool field_3c;
		long field_40[ 3 ];
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS )
		fn_006dc760_object field_4c;
#else
		SmartPtr< fn_0046de63_Object > field_4c;
#endif
		bool field_50[ 3 ];
	};
}

#ifdef WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
// MATCH-ONLY: the constructor claimed at 0x005d7fc3, for the library's units, which expand it.
inline WONAPI::SocketOp::SocketOp( long param_1 ) :
	field_3c( false ),
	field_4c( reinterpret_cast< fn_0046de63_Object* >( param_1 ) )
{
	WONAPI_STORE_VFTABLE( g_007b4b48 );
	for( int i = 0; i < 3; i++ )
	{
		field_50[ i ] = false;
		field_40[ i ] = -1;
	}
}
#endif

// 0x005d7ed9 expands the constructor and allocates 0x68 bytes.
// HYPOTHESIS: the parameters' names and order; the two flags' meaning is not known.
namespace WONAPI { class ConnectOp : public WONAPI::SocketOp
	{
	public:
		ConnectOp( const fn_006cf290_object& address, long param_2 ) :
#ifdef WONAPI_CONNECTOP_INLINE_SOCKETOP
			SocketOp( reinterpret_cast< fn_0046de63_Object* >( param_2 ) ),
#else
			SocketOp( param_2 ),
#endif
			field_54( address )
		{
			field_50[ 1 ] = true;
			field_50[ 2 ] = true;
		}
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS )
		ConnectOp( const fn_006cf290_object& address, fn_0046de63_Object* socket ) :
			SocketOp( socket ),
			field_54( address )
		{
			field_50[ 1 ] = true;
			field_50[ 2 ] = true;
		}
#endif
#ifdef WONAPI_SOCKETOP_DTOR_DECLARED	// MATCH-ONLY: as in SocketOp
		virtual ~ConnectOp();
#endif
#ifdef WONAPI_SOCKETOP_SMALL_MEMBERS	// MATCH-ONLY: as in SocketOp
		// HYPOTHESIS: slots of the vftable; which ones is not known.
		int fn_006cf260();
		int fn_006cf270();
#endif

	private:
		fn_006cf290_object field_54;
	};
}

namespace WONAPI { class SendBytesOp : public WONAPI::SocketOp
	{
	public:
		SendBytesOp( fn_0046de63_object* data, long param_2 );	// 0x005d825f
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS ) || defined( WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR ) || defined( WONAPI_SENDBYTESOP_INLINE_CONSTRUCTOR )	// MATCH-ONLY: as in SocketOp
		virtual ~SendBytesOp();	// 0x005d82ed
#endif
#ifdef WONAPI_SOCKETOP_SMALL_MEMBERS	// MATCH-ONLY: as in SocketOp
		int fn_006d1120();	// HYPOTHESIS: a slot of the vftable
		int fn_006d1140();	// a slot of the vftable
#endif
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS )
		SendBytesOp( fn_0046de63_object* data, fn_0046de63_Object* socket ) :
			SocketOp( socket ),
			field_54( data ? reinterpret_cast< const void* >( data->m08 ) : 0, data ? data->m0c : 0 ),
			field_60( reinterpret_cast< SendMsgOp* >( data ) )
		{
			WONAPI_STORE_VFTABLE( g_007b4b80 );
			field_50[ 1 ] = true;
		}

	protected:
		// MATCH-ONLY: the constructor without data, as 0x006cedb0 expands it: it calls SocketOp's.
		SendBytesOp( fn_0046de63_Object* socket ) :
			SocketOp( reinterpret_cast< long >( socket ) ),
			field_54( 0, 0 ),
			field_60( 0 )
		{
			WONAPI_STORE_VFTABLE( g_007b4b80 );
			field_50[ 1 ] = true;
		}
#endif

	protected:	// 0x006d11e0, a member of SendMsgOp, uses both
		fn_006e16c0_object field_54;
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS ) || defined( WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR )
		SmartPtr< SendMsgOp > field_60;
#else
		SmartPtr< fn_0046de63_Object > field_60;
#endif
	};
}

#ifdef WONAPI_SENDBYTESOP_INLINE_CONSTRUCTOR
// MATCH-ONLY: 0x006e65a0 expands the constructor 0x005d825f, with the counted pointer's; only the
// unit that sets the switch sees this body.
inline WONAPI::SendBytesOp::SendBytesOp( fn_0046de63_object* data, long param_2 ) :
	SocketOp( param_2 ),
	field_54( data ? reinterpret_cast< const void* >( data->m08 ) : 0, data ? data->m0c : 0 ),
	field_60( reinterpret_cast< fn_0046de63_Object* >( data ) )
{
	WONAPI_STORE_VFTABLE( g_007b4b80 );
	field_50[ 1 ] = true;
}
#endif

#if defined( WONAPI_SENDMSGOP_POINTER_DECLARED )
class tObject_006e15b0;
#endif

namespace WONAPI { class SendMsgOp : public WONAPI::SendBytesOp
	{
	public:
		// HYPOTHESIS: the parameters' names.
		SendMsgOp( fn_0046de63_object* data, long param_2 );	// 0x005d8845
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS )
		SendMsgOp( fn_0046de63_object* data, fn_0046de63_Object* socket ) :
			SendBytesOp( socket ),
			field_64( reinterpret_cast< SendMsgOp* >( data ) )
		{
			WONAPI_STORE_VFTABLE( g_007b4b64 );
		}
#endif
#if defined( WONAPI_SENDMSGOP_POINTER_DECLARED )
		// MATCH-ONLY: the body of 0x005d8845 as an overload: 0x005d80e1 expands it and 0x005d870f, in
		// the same unit, calls the other.
		SendMsgOp( tObject_006e15b0* data, long param_2 ) :
			SendBytesOp( 0, param_2 ),
			field_64( reinterpret_cast< SendMsgOp* >( data ) )
		{
			WONAPI_STORE_VFTABLE( g_007b4b64 );
		}
#endif
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS ) || defined( WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR )	// MATCH-ONLY: as in SocketOp
		virtual ~SendMsgOp();	// 0x005d8342
#endif
#ifdef WONAPI_SOCKETOP_SMALL_MEMBERS	// MATCH-ONLY: as in SocketOp
		int fn_006d11e0();	// a slot of the vftable
#endif

	private:
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS ) || defined( WONAPI_SENDMSGOP_POINTER_DECLARED )
		SmartPtr< SendMsgOp > field_64;
#else
		SmartPtr< fn_0046de63_Object > field_64;
#endif
	};
}

#ifdef WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR
// MATCH-ONLY: 0x006df3b0 expands the constructors 0x005d825f and 0x005d8845; only a unit that sets
// the switch sees these bodies.
inline WONAPI::SendBytesOp::SendBytesOp( fn_0046de63_object* data, long param_2 ) :
	SocketOp( param_2 ),
	field_54( data ? reinterpret_cast< const void* >( data->m08 ) : 0, data ? data->m0c : 0 ),
	field_60( reinterpret_cast< SendMsgOp* >( data ) )
{
	WONAPI_STORE_VFTABLE( g_007b4b80 );
	field_50[ 1 ] = true;
}

inline WONAPI::SendMsgOp::SendMsgOp( fn_0046de63_object* data, long param_2 ) :
	SendBytesOp( 0, param_2 ),
	field_64( reinterpret_cast< fn_0046de63_Object* >( data ) )
{
	WONAPI_STORE_VFTABLE( g_007b4b64 );
}
#endif

#ifdef WONAPI_RECVMSGOP_MEMBERS	// MATCH-ONLY: more declarations here move two reloads in 0x005d6617
#include "unsorted/tObject_006e3240.h"
#endif

namespace WONAPI { class RecvBytesOp : public WONAPI::SocketOp
	{
	public:
		RecvBytesOp( long param_1, fn_0046de63_Object* param_2 );	// 0x006d0600
#ifdef WONAPI_SMALL_MEMBERS	// MATCH-ONLY: as in SocketOp
		long fn_006d0cd0();
#ifndef WONAPI_RECVMSGOP_MEMBERS	// declared with those below
		int fn_006d0880();
#endif
		// HYPOTHESIS: makes another operation with the same length and socket.
		RecvBytesOp* fn_006d06f0();
#endif
#if ( defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS ) || defined( WONAPI_SOCKETOP_DTOR_DECLARED ) ) && !defined( WONAPI_RECVBYTESOP_DTOR_IMPLICIT )	// MATCH-ONLY: as in SocketOp
		virtual ~RecvBytesOp();	// 0x005d7c9c
#endif
#ifdef WONAPI_RECVMSGOP_MEMBERS
		int fn_006d07f0();	// a slot of the vftable, called directly
		int fn_006d0880();	// a slot of the vftable, called directly

	protected:
#else

	private:
#endif
		WriteBuffer field_54;
		SmartPtr< fn_0046de63_Object > field_68;
		// HYPOTHESIS: the types of the plain members; only the constructor's stores are known. They
		// stay arrays because more declarations here move two reloads in 0x005d6617.
		long field_6c[ 3 ];
		std::string field_78;
		char field_88[ 0x90 - 0x88 ];	// a flag, and a long at +0x8c
		SmartPtr< fn_0046de63_Object > field_90;
		char field_94[ 0x9c - 0x94 ];
	};
}

namespace WONAPI { class RecvMsgOp : public WONAPI::RecvBytesOp
	{
	public:
		RecvMsgOp( long param_1, fn_0046de63_Object* param_2 ) : RecvBytesOp( param_1, param_2 )
		{
			WONAPI_STORE_VFTABLE( g_007b4b04 );
		}
#if defined( WONAPI__SocketOp_LIBRARY_CONSTRUCTORS ) || defined( WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR ) || defined( WONAPI_RECVMSGOP_DTOR_DECLARED )	// MATCH-ONLY: as in SocketOp; the last is set by unsorted/fn_006DE000.cpp alone
		virtual ~RecvMsgOp();	// 0x005d7c60
#endif
		// HYPOTHESIS: makes a new receive operation over the same object at +0x4c.
		RecvMsgOp* fn_005d7bf0();
		// HYPOTHESIS: returns its own reference to the object at +0x9c.
		SmartPtr< fn_0046de63_Object > fn_005d86d8();
#ifdef WONAPI_RECVMSGOP_MEMBERS
		// HYPOTHESIS: members of this class: they use the message at +0x9c and the dword after it.
		// HYPOTHESIS: returns its own reference to a byte block; the class it belongs to.
		tRef_006e15b0 fn_006ced70();
		int fn_006d0e80();	// a slot of the vftable
		int fn_006d0ed0();
		int fn_006d1030();
		int fn_006d10f0();
#endif

	private:
#ifdef WONAPI_RECVMSGOP_MEMBERS
		tRef_006e15b0 field_9c;	// the message, a byte block
		long field_a0;	// HYPOTHESIS: the step the operation is at
#else
		SmartPtr< fn_0046de63_Object > field_9c;
		char field_a0[ 0x04 ];
#endif
	};
}

#endif
