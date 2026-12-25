//	nAsyncShipProcedures__tGetSupplyDockInfo.h
//
//	Name from the exe's RTTI (.?AVtGetSupplyDockInfo@nAsyncShipProcedures@@), vftable 0x007b3204. The constructor is 0x00587af1;
//	0x0058df9d allocates 0x70 bytes for one.
//
#if !defined( nAsyncShipProcedures__tGetSupplyDockInfo_h )
#define nAsyncShipProcedures__tGetSupplyDockInfo_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest.h"

namespace nAsyncShipProcedures { class tGetSupplyDockInfo : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tGetSupplyDockInfo( void* relay );
		virtual ~tGetSupplyDockInfo();
		// The callbacks the constructor registers for messages 5, 6 and 7.
		void fn_00587c36( const nDataStore::tBuffer* buffer );
		void fn_00587d2d( const nDataStore::tBuffer* buffer );
		void fn_00587eac( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: what the callbacks do when there is nothing to answer with.
		void fn_00588050();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
		nStoredProcedureArguments::tGetSupplyDockInfoRequest field_48;
	};
}

typedef char nAsyncShipProcedures_tGetSupplyDockInfo_size_is_0x70[ sizeof( nAsyncShipProcedures::tGetSupplyDockInfo ) == 0x70 ? 1 : -1 ];

#endif
