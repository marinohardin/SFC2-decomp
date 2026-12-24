//	nAsyncShipProcedures__tInitialize.h
//
//	Name from the exe's RTTI (.?AVtInitialize@nAsyncShipProcedures@@), vftable 0x007b3230. The constructor is 0x005880fb;
//	0x0058de0c allocates 0x48 bytes for one.
//
#if !defined( nAsyncShipProcedures__tInitialize_h )
#define nAsyncShipProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncShipProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tInitialize( void* relay );
		virtual ~tInitialize();
		// HYPOTHESIS: the callbacks the constructor registers for messages 0, 1 and 2.
		void fn_00588205( const nDataStore::tBuffer* buffer );
		void fn_00588302( const nDataStore::tBuffer* buffer );
		void fn_00588482( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

typedef char nAsyncShipProcedures_tInitialize_size_is_0x48[ sizeof( nAsyncShipProcedures::tInitialize ) == 0x48 ? 1 : -1 ];

#endif
