//	nAsyncInfoProcedures__tInitialize.h
//
//	The info server's initialize procedure. Only what the rebuilt functions need is declared yet.
//
#if !defined( nAsyncInfoProcedures__tInitialize_h )
#define nAsyncInfoProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncInfoProcedures@@).
namespace nAsyncInfoProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter types; 0x005d2576 passes the builder and its member at +0xd0.
		tInitialize( void* param_1, void* param_2 );
		virtual ~tInitialize();

		// The callbacks the constructor registers, for messages 0 and 1.
		void fn_005d137a( const nDataStore::tBuffer* pBuffer );
		void fn_005d1413( const nDataStore::tBuffer* pBuffer );

	protected:
		// HYPOTHESIS: two pointers, as in the chat server's procedure; 0x005d2576 allocates 0x4c
		// bytes for one.
		void* field_44;
		void* field_48;
	};
}

typedef char nAsyncInfoProcedures_tInitialize_size_is_0x4c[ sizeof( nAsyncInfoProcedures::tInitialize ) == 0x4c ? 1 : -1 ];

#endif
