//	nAsyncMapProcedures__tCharacterLoggedOn.h
//
//	Name and base (nSwitch::tAsyncProcedure) from the exe's RTTI; vftable 0x007b3cc8, which
//	overrides only the destructor (0x005aa3f2, scalar deleting destructor 0x005aa3d6).
//
#if !defined( nAsyncMapProcedures__tCharacterLoggedOn_h )
#define nAsyncMapProcedures__tCharacterLoggedOn_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tCharacterLoggedOn : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterLoggedOn();

		// HYPOTHESIS: the members past tAsyncProcedure's 0x44 bytes are not recovered; the
		// destructor sets up an exception frame, so at least one of them has a destructor.
		char	pad44[0x4c - 0x44];
	};
}

// HYPOTHESIS: 0x4c bytes, the RTTI class estimate.
typedef char nAsyncMapProcedures_tCharacterLoggedOn_size_is_0x4c[ sizeof( nAsyncMapProcedures::tCharacterLoggedOn ) == 0x4c ? 1 : -1 ];

#endif
