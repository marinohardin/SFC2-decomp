//	WONAPI__PeerAuthOp.h: the operation that opens a session with a peer.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__PeerAuthOp_h
#define WONAPI__PeerAuthOp_h 1

#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006de910_owner.h"

// Name from the exe's RTTI.HYPOTHESIS: the parameters' types and the members, from 0x006ded20,
// which allocates 0x2238 bytes. No destructor is declared: the original's code for it is not known.
namespace WONAPI { class PeerAuthOp : public WONAPI::AsyncOp
	{
	public:
		PeerAuthOp( const fn_006cf290_object& address, fn_006d5300_store* store, int param_3,
			fn_006d0110_owner* socket, bool param_5 );	// 0x006da830

		char field_3c[ 0xb0 - 0x3c ];
		int field_b0;
		char field_b4[ 0x2230 - 0xb4 ];
		fn_0046de63_Object* field_2230;
		char field_2234[ 0x04 ];
	};
}

#endif
