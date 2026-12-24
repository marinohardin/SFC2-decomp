//	nAsyncMapProcedures__tMoveRequest.h
//
//	Name from the exe's RTTI (.?AVtMoveRequest@nAsyncMapProcedures@@), vftable 0x007b3f98. The constructor is 0x005b0452;
//	0x005c1361 allocates 0x88 bytes for one.
//
#if !defined( nAsyncMapProcedures__tMoveRequest_h )
#define nAsyncMapProcedures__tMoveRequest_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"

namespace nAsyncMapProcedures { class tMoveRequest : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tMoveRequest( void* relay );
		virtual ~tMoveRequest();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 6 and 7.
		void fn_005b0571( const nDataStore::tBuffer* buffer );
		void fn_005b064c( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
		nStoredProcedureArguments::tMetaMapMoveRequest field_48;
	};
}

typedef char nAsyncMapProcedures_tMoveRequest_size_is_0x88[ sizeof( nAsyncMapProcedures::tMoveRequest ) == 0x88 ? 1 : -1 ];

#endif
