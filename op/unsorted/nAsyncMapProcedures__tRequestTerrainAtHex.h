// nAsyncMapProcedures::tRequestTerrainAtHex, shared by its unit file and
// unsorted/nAsyncMapProcedures__tRequestTerrainAtHex.cpp.
// Name from the exe's RTTI.

#if !defined( nAsyncMapProcedures__tRequestTerrainAtHex_h )
#define nAsyncMapProcedures__tRequestTerrainAtHex_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tRequestTerrainAtHex : public nSwitch::tAsyncProcedure
	{
	public:
		tRequestTerrainAtHex( void* MapCtlrS );		// STARFLEETOP 0x005b349b
		virtual ~tRequestTerrainAtHex();

		void fn_005b3556( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the constructor stores its argument at +0x44.
		void* fMapCtlr;
	};
}

#endif
