//	WONAPI__SocketOp.h
//
//	The socket operations of the lobby service. Names and bases from the exe's RTTI; the members
//	are only what the destructors read.
//
#if !defined( WONAPI__SocketOp_h )
#define WONAPI__SocketOp_h

#include "unsorted/fn_0046de63_Object.h"

// Name from the exe's RTTI (WONAPI::SmartPtr<WONAPI::AsyncOp> is an argument of a template there).
// HYPOTHESIS: the member's name, and that the destructors below release through this template.
namespace WONAPI { template< class T > class SmartPtr
	{
	public:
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
		char field_04[ 0x4c - 0x04 ];
	};
}

// The classes below declare no destructor: the original's store no vftable.
// HYPOTHESIS: what each smart pointer points at.
// 0x005d7d05 is SocketOp's: SendBytesOp's destructor calls it, and SocketOp is SendBytesOp's base
// in the RTTI. ConnectOp derives from SocketOp too.
namespace WONAPI { class SocketOp : public WONAPI::AsyncOp
	{
	private:
		SmartPtr< fn_0046de63_Object > field_4c;
	};
}

namespace WONAPI { class SendBytesOp : public WONAPI::SocketOp
	{
	private:
		char field_50[ 0x60 - 0x50 ];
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
		// HYPOTHESIS: implicit in the original too; declared until its members are recovered.
		virtual ~RecvBytesOp();	// 0x005d7c9c

	private:
		char field_50[ 0x9c - 0x50 ];
	};
}

namespace WONAPI { class RecvMsgOp : public WONAPI::RecvBytesOp
	{
	private:
		SmartPtr< fn_0046de63_Object > field_9c;
	};
}

#endif
