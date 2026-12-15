//	nAsyncClientMapProcedures__tUpdateFleetIcons.h
//
//	Name from the exe's RTTI (.?AVtUpdateFleetIcons@nAsyncClientMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b4f8c; scalar deleting destructor 0x005e1876,
//	destructor 0x005e1892.
//
#if !defined( nAsyncClientMapProcedures__tUpdateFleetIcons_h )
#define nAsyncClientMapProcedures__tUpdateFleetIcons_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMapProcedures { class tUpdateFleetIcons : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tUpdateFleetIcons();

		// HYPOTHESIS: the callback registered for the fleet icon message (the RTTI names a
		// tMemberCallback<tUpdateFleetIcons,const nDataStore::tBuffer*>).
		void fn_005e189d( const nDataStore::tBuffer* buffer );
	};
}

// HYPOTHESIS: the size; no member of the procedure's own is recovered.
typedef char nAsyncClientMapProcedures_tUpdateFleetIcons_size_is_0x44[ sizeof( nAsyncClientMapProcedures::tUpdateFleetIcons ) == 0x44 ? 1 : -1 ];

#endif
