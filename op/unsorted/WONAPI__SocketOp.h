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
		T* get() const { return m_value; }
		~SmartPtr()
		{
			if( m_value )
				m_value->fn_0046de63();
		}

	private:
		T* m_value;
	};
}

// The exe's RTTI gives it a base of its own (WONAPI::RefCount), kept here in the unnamed bytes.
namespace WONAPI { class AsyncOp
	{
	public:
		virtual ~AsyncOp();	// 0x006e0440

	private:
		char field_04[ 0x3c - 0x04 ];
	};
}

// HYPOTHESIS: the buffer at +0x54 of a receive operation; only its destructor's name is known.
namespace WONAPI { class WriteBuffer
	{
	public:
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

// The classes below declare no destructor: the original's store no vftable.
// HYPOTHESIS: what each smart pointer points at.
// 0x005d7d05 is SocketOp's: SendBytesOp's destructor calls it, and SocketOp is SendBytesOp's base
// in the RTTI. ConnectOp derives from SocketOp too.
namespace WONAPI { class SocketOp : public WONAPI::AsyncOp
	{
	public:
		SocketOp( long param_1 );	// 0x005d7fc3

	protected:
		char field_3c[ 0x4c - 0x3c ];
		SmartPtr< fn_0046de63_Object > field_4c;
	};
}

namespace WONAPI { class SendBytesOp : public WONAPI::SocketOp
	{
	public:
		SendBytesOp( fn_0046de63_object* data, long param_2 );	// 0x005d825f

	private:
		bool field_50;
		bool field_51;
		fn_006e16c0_object field_54;
		SmartPtr< fn_0046de63_Object > field_60;
	};
}

namespace WONAPI { class SendMsgOp : public WONAPI::SendBytesOp
	{
	private:
		SmartPtr< fn_0046de63_Object > field_64;
	};
}

namespace WONAPI { class RecvBytesOp : public WONAPI::SocketOp
	{
	public:
		RecvBytesOp( long param_1, fn_0046de63_Object* param_2 );	// 0x006d0600

	private:
		char field_50[ 0x04 ];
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
		// HYPOTHESIS: makes a new receive operation over the same object at +0x4c.
		RecvMsgOp* fn_005d7bf0();

	private:
		SmartPtr< fn_0046de63_Object > field_9c;
		char field_a0[ 0x04 ];
	};
}

#endif
