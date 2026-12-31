//	WONAPI__PeerAuthOp.h: the operation that opens a session with a peer.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__PeerAuthOp_h
#define WONAPI__PeerAuthOp_h 1

#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006de910_owner.h"

// MATCH-ONLY: unsorted/fn_006DA000.cpp sets the switch to see the real base and the members, which
// the constructor builds; the other unit only calls it.
#ifdef WONAPI_PEERAUTHOP_MEMBERS
#define WONAPI_SERVEROP_CONSTRUCTOR_DECLARED
#include "unsorted/WONAPI__ServerOp.h"
#include "unsorted/fn_006d9a90_object.h"
#include "unsorted/fn_006daac0_object.h"
#define WONAPI_PEERAUTHOP_BASE WONAPI::ServerOp
#else
#define WONAPI_PEERAUTHOP_BASE WONAPI::AsyncOp
#endif

// Name from the exe's RTTI. HYPOTHESIS: the parameters' types and the members, from 0x006ded20,
// which allocates 0x2238 bytes. No destructor is declared: the original's (0x006daac0)
// stores no vftable.
namespace WONAPI { class PeerAuthOp : public WONAPI_PEERAUTHOP_BASE
	{
	public:
		PeerAuthOp( const fn_006cf290_object& address, fn_006d5300_store* store, int param_3,
			fn_006d0110_owner* socket, bool param_5 );	// 0x006da830

#ifdef WONAPI_PEERAUTHOP_MEMBERS
		bool fn_006dac40( WONAPI::AsyncOp* op, int kind );	// HYPOTHESIS: a slot of the vftable, declared as a plain member
		void fn_006db340();	// HYPOTHESIS: another slot, declared the same way

		int field_88;	// the kind of the session
		char field_8c[ 0x9c - 0x8c ];
		fn_006cf290_object field_9c;
		int field_b0;
		fn_006d9a90_ref field_b4;	// HYPOTHESIS: the owner of the certificates
		__declspec( property( get = fn_object ) ) fn_006d9a90_object& field_b8;
		fn_006d9a90_object& fn_object() { return reinterpret_cast< fn_006d9a90_object& >( m_object ); }
		fn_006daac0_object m_object;	// MATCH-ONLY: field_b8, by the class whose destructor is expanded
#else
		char field_3c[ 0xb0 - 0x3c ];
		int field_b0;
		char field_b4[ 0x2230 - 0xb4 ];
		fn_0046de63_Object* field_2230;
		char field_2234[ 0x04 ];
#endif
	};
}

#endif
