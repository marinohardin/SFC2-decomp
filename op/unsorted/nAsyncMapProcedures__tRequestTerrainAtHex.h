//	nAsyncMapProcedures__tRequestTerrainAtHex.h
//
//	nAsyncMapProcedures::tRequestTerrainAtHex, a procedure of the map server. Name from the exe's RTTI, vftable
//	0x007b40d4. The constructor is 0x005b349b; scalar deleting destructor 0x005b352f, destructor
//	0x005b354b.
//
#if !defined( nAsyncMapProcedures__tRequestTerrainAtHex_h )
#define nAsyncMapProcedures__tRequestTerrainAtHex_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tRequestTerrainAtHex : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tRequestTerrainAtHex( void* relay );
		virtual ~tRequestTerrainAtHex();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
