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
		T* get() const { return m_value; }
		~SmartPtr()
		{
			if( m_value )
				reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63();
		}

	private:
		T* m_value;
	};
}

// The exe's RTTI gives it a base of its own (WONAPI::RefCount), kept here in the unnamed bytes.
namespace WONAPI { class AsyncOp
	{
	public:
		AsyncOp();	// 0x006e03d0
		virtual ~AsyncOp();	// 0x006e0440

	private:
		char field_04[ 0x20 - 0x04 ];

	public:
		// HYPOTHESIS: 0x005d7ed9 assigns it the connection's member at +0x128 through 0x005d91cc.
		fn_005d91cc_object field_20;

	private:
		char field_24[ 0x30 - 0x24 ];

	public:
		// HYPOTHESIS: the dword 0x005d8ab2 tests before it queues its work item; type and meaning
		// are not known.
		long field_30;

	private:
		char field_34[ 0x3c - 0x34 ];
	};
}

// HYPOTHESIS: the buffer at +0x54 of a receive operation; only its destructor's name is known.
namespace WONAPI { class WriteBuffer
	{
	public:
		// HYPOTHESIS: the parameter's type; its callers pass 4, the size of the length in front.
		WriteBuffer( unsigned char param_1 );	// 0x006e3280
		~WriteBuffer();	// 0x006e32d0

	private:
		char field_00[ 0x14 ];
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

// MATCH-ONLY: unused; with three declarations fewer above this point VC6 swaps two reloads in
// 0x005d6617.
typedef char fn_005d6617_pad1;
typedef char fn_005d6617_pad2;
typedef char fn_005d6617_pad3;

// The classes below declare no destructor: the original's store no vftable.
// HYPOTHESIS: what each smart pointer points at.
// 0x005d7d05 is SocketOp's: SendBytesOp's destructor calls it, and SocketOp is SendBytesOp's base
// in the RTTI. ConnectOp derives from SocketOp too.
namespace WONAPI { class SocketOp : public WONAPI::AsyncOp
	{
	public:
		SocketOp( long param_1 );	// 0x005d7fc3
#if defined( WONAPI_SOCKETOP_INLINE_CONSTRUCTOR ) || defined( WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR )	// MATCH-ONLY: keeps a copy of 0x005d7d05 out of that unit
		virtual ~SocketOp();
#endif

	protected:
		// HYPOTHESIS: the types and meaning of the members; only the constructor's stores are known.
		bool field_3c;
		long field_40[ 3 ];
		SmartPtr< fn_0046de63_Object > field_4c;
		bool field_50[ 3 ];
	};
}

#ifdef WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
// MATCH-ONLY: 0x006db040 expands the constructor that 0x005d7ed9 calls; only a unit that sets the
// switch sees this body.
inline WONAPI::SocketOp::SocketOp( long param_1 ) :
	field_3c( false ),
	field_4c( reinterpret_cast< fn_0046de63_Object* >( param_1 ) )
{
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
			SocketOp( param_2 ),
			field_54( address )
		{
			field_50[ 1 ] = true;
			field_50[ 2 ] = true;
		}
#ifdef WONAPI_SOCKETOP_INLINE_CONSTRUCTOR	// MATCH-ONLY: as in SocketOp
		virtual ~ConnectOp();
#endif

	private:
		fn_006cf290_object field_54;
	};
}

#ifdef WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR
// MATCH-ONLY: 0x006df3b0 calls the first of its two smart pointers' constructors and expands the
// second; the one it calls is 0x005d8e02, claimed as this instance. A specialization that only
// declares, so that the unit has no body to expand.
namespace WONAPI { class SendMsgOp; }
namespace WONAPI { template<> class SmartPtr< WONAPI::SendMsgOp >
	{
	public:
		SmartPtr( WONAPI::SendMsgOp* value );
		~SmartPtr();

	private:
		WONAPI::SendMsgOp* m_value;
	};
}
typedef WONAPI::SendMsgOp fn_005d8e02_target;
#else
typedef fn_0046de63_Object fn_005d8e02_target;
#endif

namespace WONAPI { class SendBytesOp : public WONAPI::SocketOp
	{
	public:
		SendBytesOp( fn_0046de63_object* data, long param_2 );	// 0x005d825f
#ifdef WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR	// MATCH-ONLY: as in SocketOp
		virtual ~SendBytesOp();
#endif

	private:
		fn_006e16c0_object field_54;
		SmartPtr< fn_005d8e02_target > field_60;
	};
}

namespace WONAPI { class SendMsgOp : public WONAPI::SendBytesOp
	{
	public:
		// HYPOTHESIS: the parameters' names.
		SendMsgOp( fn_0046de63_object* data, long param_2 );	// 0x005d8845
#ifdef WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR	// MATCH-ONLY: as in SocketOp
		virtual ~SendMsgOp();
#endif

	private:
		SmartPtr< fn_0046de63_Object > field_64;
	};
}

#ifdef WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR
// MATCH-ONLY: 0x006df3b0 expands the constructors 0x005d825f and 0x005d8845; only a unit that sets
// the switch sees these bodies.
inline WONAPI::SendBytesOp::SendBytesOp( fn_0046de63_object* data, long param_2 ) :
	SocketOp( param_2 ),
	field_54( data ? reinterpret_cast< const void* >( data->m08 ) : 0, data ? data->m0c : 0 ),
	field_60( reinterpret_cast< fn_005d8e02_target* >( data ) )
{
	field_50[ 1 ] = true;
}

inline WONAPI::SendMsgOp::SendMsgOp( fn_0046de63_object* data, long param_2 ) :
	SendBytesOp( 0, param_2 ),
	field_64( reinterpret_cast< fn_0046de63_Object* >( data ) )
{
}
#endif

namespace WONAPI { class RecvBytesOp : public WONAPI::SocketOp
	{
	public:
		RecvBytesOp( long param_1, fn_0046de63_Object* param_2 );	// 0x006d0600
#ifdef WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR	// MATCH-ONLY: as in SocketOp
		virtual ~RecvBytesOp();
#endif

	private:
		WriteBuffer field_54;
		SmartPtr< fn_0046de63_Object > field_68;
		char field_6c[ 0x78 - 0x6c ];
		std::string field_78;
		char field_88[ 0x90 - 0x88 ];
		SmartPtr< fn_0046de63_Object > field_90;
		char field_94[ 0x9c - 0x94 ];
	};
}

namespace WONAPI { class RecvMsgOp : public WONAPI::RecvBytesOp
	{
	public:
		RecvMsgOp( long param_1, fn_0046de63_Object* param_2 ) : RecvBytesOp( param_1, param_2 ) {}
#ifdef WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR	// MATCH-ONLY: as in SocketOp
		virtual ~RecvMsgOp();
#endif
		// HYPOTHESIS: makes a new receive operation over the same object at +0x4c.
		RecvMsgOp* fn_005d7bf0();
		// HYPOTHESIS: returns its own reference to the object at +0x9c.
		SmartPtr< fn_0046de63_Object > fn_005d86d8();

	private:
		SmartPtr< fn_0046de63_Object > field_9c;
		char field_a0[ 0x04 ];
	};
}

#endif
