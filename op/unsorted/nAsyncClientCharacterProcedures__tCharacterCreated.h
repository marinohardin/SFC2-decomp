//	nAsyncClientCharacterProcedures__tCharacterCreated.h
//
//	Name and base (nSwitch::tAsyncProcedure) from the exe's RTTI.

#if !defined( nAsyncClientCharacterProcedures__tCharacterCreated_h )
#define nAsyncClientCharacterProcedures__tCharacterCreated_h

#include "Switch/AsyncProcedure.h"

class tCharacterLogOnRelayC;

// The constructor (0x005f0969; the symbol table lists it under the member callback template
// whose vtable it stores) takes the relay and one more argument.
namespace nAsyncClientCharacterProcedures { class tCharacterCreated : public nSwitch::tAsyncProcedure
	{
	public:
		tCharacterCreated( tCharacterLogOnRelayC* relay, void* arg );
		virtual ~tCharacterCreated();

		// HYPOTHESIS: the members past tAsyncProcedure's 0x44 bytes are not recovered.
		char	pad44[0x4c - 0x44];
	};
}

// 0x4c bytes: tCharacterLogOnRelayC::fn_005f1409 news 0x4c for it.
typedef char nAsyncClientCharacterProcedures_tCharacterCreated_size_is_0x4c[ sizeof( nAsyncClientCharacterProcedures::tCharacterCreated ) == 0x4c ? 1 : -1 ];

#endif
