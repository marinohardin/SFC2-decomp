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
		tCharacterCreated( tCharacterLogOnRelayC* relay, void* ctlr );
		virtual ~tCharacterCreated();

		// HYPOTHESIS: the callback for the message the constructor registers, 3.
		void fn_005f0a2a( const nDataStore::tBuffer* buffer );

		// HYPOTHESIS: the constructor's two arguments, kept in this order.
		void*					field_44;
		tCharacterLogOnRelayC*	field_48;
	};
}

// 0x4c bytes: tCharacterLogOnRelayC::fn_005f1409 news 0x4c for it.
typedef char nAsyncClientCharacterProcedures_tCharacterCreated_size_is_0x4c[ sizeof( nAsyncClientCharacterProcedures::tCharacterCreated ) == 0x4c ? 1 : -1 ];

#endif
