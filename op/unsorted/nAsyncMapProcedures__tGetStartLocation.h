// nAsyncMapProcedures::tGetStartLocation, shared by its unit file and
// unsorted/nAsyncMapProcedures__tGetStartLocation.cpp.
// Name from the exe's RTTI.

#if !defined( nAsyncMapProcedures__tGetStartLocation_h )
#define nAsyncMapProcedures__tGetStartLocation_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tGetStartLocation : public nSwitch::tAsyncProcedure
	{
	public:
		tGetStartLocation( void* ctlr );		// STARFLEETOP 0x005ac897
		virtual ~tGetStartLocation();

		void fn_005ac952( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the constructor stores its argument at +0x44.
		void* fCtlr;
	};
}

#endif
