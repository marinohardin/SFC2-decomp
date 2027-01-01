//	WONAPI__RecvCRMsgOp.h: a receive operation of the lobby service. Name from the exe's RTTI.

#if !defined( WONAPI__RecvCRMsgOp_h )
#define WONAPI__RecvCRMsgOp_h

#include "unsorted/WONAPI__SocketOp.h"

// 0x006cefc0 and 0x006e7160 expand the constructor and allocate 0x6c bytes.
// HYPOTHESIS: the parameter, the members' types and what the smart pointer points at.
namespace WONAPI { class RecvCRMsgOp : public WONAPI::SocketOp
	{
	public:
		RecvCRMsgOp( long param_1 ) :
			SocketOp( param_1 ),
			field_54( 0 )
		{
			field_50[ 0 ] = true;
		}
#ifdef WONAPI_RECVCRMSGOP_DTOR_DECLARED	// MATCH-ONLY: for a unit that calls 0x006cf1c0 and has no copy of it
		virtual ~RecvCRMsgOp();
#endif
#ifdef WONAPI_SOCKETOP_DTOR_EXPANDED	// MATCH-ONLY: set by unsorted/fn_006CF000.cpp alone
		RecvCRMsgOp( fn_0046de63_Object* socket ) :
			SocketOp( socket ),
			field_54( 0 )
		{
			field_50[ 0 ] = true;
		}
		// HYPOTHESIS: a slot of the vftable; makes a new receive operation over the same socket.
		RecvCRMsgOp* fn_006cf0e0();
#endif
		// HYPOTHESIS: empties the received data and calls slot 4.
		void fn_006d0cf0();
		int fn_006d0d30();

	private:
		WriteBuffer field_54;
		SmartPtr< fn_0046de63_Object > field_68;
	};
}

#endif
