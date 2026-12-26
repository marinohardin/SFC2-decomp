//	nAsyncChatPanelProcedures__tInitialize.h
//
//	Name from the exe's RTTI (.?AVtInitialize@nAsyncChatPanelProcedures@@), vftable 0x007b5844. The constructor is 0x005f6dc8;
//	0x005fc7c3 allocates 0x60 bytes for one.
//
#if !defined( nAsyncChatPanelProcedures__tInitialize_h )
#define nAsyncChatPanelProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"
#include <map>

namespace nAsyncChatPanelProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the second parameter's meaning and both types; the builder passes itself first.
		tInitialize( void* relay, void* param_2 );
		virtual ~tInitialize();
		virtual void vfunction5();
		// HYPOTHESIS: the handlers the constructor registers for the messages 0, 2 and 1.
		void fn_005f6ef7( const nDataStore::tBuffer* pBuffer );
		void fn_005f6fa2( const nDataStore::tBuffer* pBuffer );
		void fn_005f7113( const nDataStore::tBuffer* pBuffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its first argument).
		void* field_44;
		// HYPOTHESIS: the constructor's second argument, the builder's member at +0xd8.
		void* field_48;
		// The destructor of this tree is 0x005c8a22, known in the symbol table as a map of two
		// unsigned longs. HYPOTHESIS: the key and value types (the linker folds equal bodies).
		std::map<unsigned long, unsigned long> field_4c;
	};
}

typedef char nAsyncChatPanelProcedures_tInitialize_size_is_0x60[ sizeof( nAsyncChatPanelProcedures::tInitialize ) == 0x60 ? 1 : -1 ];

#endif
