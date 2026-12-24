//	nAsyncClientMapProcedures__tMapChange.h
//
//	Name from the exe's RTTI (.?AVtMapChange@nAsyncClientMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b4e14; scalar deleting destructor 0x005e0073,
//	destructor 0x005e008f.
//
#if !defined( nAsyncClientMapProcedures__tMapChange_h )
#define nAsyncClientMapProcedures__tMapChange_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMapProcedures { class tMapChange : public nSwitch::tAsyncProcedure
	{
	public:
		tMapChange();
		virtual ~tMapChange();

		// HYPOTHESIS: the callback registered for the map change message (the RTTI names a
		// tMemberCallback<tMapChange,const nDataStore::tBuffer*>).
		void fn_005e009a( const nDataStore::tBuffer* buffer );
	};
}

// HYPOTHESIS: the size; no member of the procedure's own is recovered.
typedef char nAsyncClientMapProcedures_tMapChange_size_is_0x44[ sizeof( nAsyncClientMapProcedures::tMapChange ) == 0x44 ? 1 : -1 ];

#endif
