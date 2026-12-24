//	nAsyncChatProcedures__tInitialize.h
//
//	The chat server's initialize procedure. Only what the rebuilt functions need is declared yet.
//
#if !defined( nAsyncChatProcedures__tInitialize_h )
#define nAsyncChatProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncChatProcedures@@).
namespace nAsyncChatProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter types; the constructor only stores both.
		tInitialize( void* param_1, void* param_2 );
		virtual ~tInitialize();

		// The callback the constructor registers.
		void fn_005c8431( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
		void* field_48;
	};
}

#endif
