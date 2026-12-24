//	nAsyncClientCharacterProcedures__tCharacterLoggedOn.h
//
//	The two procedures named tCharacterLoggedOn, one per namespace, declared together: the
//	client's (nAsyncClientCharacterProcedures) and the map server's (nAsyncMapProcedures).
//	Names and base (nSwitch::tAsyncProcedure) from the exe's RTTI.
//
#if !defined( nAsyncClientCharacterProcedures__tCharacterLoggedOn_h )
#define nAsyncClientCharacterProcedures__tCharacterLoggedOn_h

#include "Switch/AsyncProcedure.h"

class tCharacterLogOnRelayC;

// vftable 0x007b5504, which overrides only the destructor (0x005f0c8f, scalar deleting
// destructor 0x005f0c73). The constructor (0x005f0baf; the symbol table lists it under the
// member callback template whose vtable it stores) takes the relay and one more argument.
namespace nAsyncClientCharacterProcedures { class tCharacterLoggedOn : public nSwitch::tAsyncProcedure
	{
	public:
		tCharacterLoggedOn( tCharacterLogOnRelayC* relay, void* arg );
		virtual ~tCharacterLoggedOn();
		// HYPOTHESIS: the callback for the message the constructor registers, 2.
		void fn_005f0c9a( const nDataStore::tBuffer* buffer );

		// HYPOTHESIS: the constructor's two arguments, kept in this order.
		void*					field_44;
		tCharacterLogOnRelayC*	field_48;
	};
}

// 0x4c bytes: tCharacterLogOnRelayC::fn_005f144d news 0x4c for it.
typedef char nAsyncClientCharacterProcedures_tCharacterLoggedOn_size_is_0x4c[ sizeof( nAsyncClientCharacterProcedures::tCharacterLoggedOn ) == 0x4c ? 1 : -1 ];

// vftable 0x007b3cc8, which overrides only the destructor (0x005aa3f2, scalar deleting
// destructor 0x005aa3d6).
namespace nAsyncMapProcedures { class tCharacterLoggedOn : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterLoggedOn();
		// The constructor (0x005aa306) keeps its argument, which its check names "ctlr", at
		// 0x44; the argument's type is not known.
		tCharacterLoggedOn( void* ctlr );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 8 and 9.
		void fn_005aa434( const nDataStore::tBuffer* buffer );
		void fn_005aa525( const nDataStore::tBuffer* buffer );

		// HYPOTHESIS: the four bytes past tAsyncProcedure's 0x44 are not recovered. The
		// destructor releases the reference held at 0x48 through a tRefCount at 0x0c of the
		// object, where nSwitch::tAddress has it.
		char	pad44[0x48 - 0x44];
		tSmartPtr<tObject_005d3679>	field_48;
	};
}

// HYPOTHESIS: 0x4c bytes, the RTTI class estimate.
typedef char nAsyncMapProcedures_tCharacterLoggedOn_size_is_0x4c[ sizeof( nAsyncMapProcedures::tCharacterLoggedOn ) == 0x4c ? 1 : -1 ];

#endif
