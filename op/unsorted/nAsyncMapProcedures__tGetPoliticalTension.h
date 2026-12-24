// nAsyncMapProcedures::tGetPoliticalTension, shared by its unit file and
// unsorted/nAsyncMapProcedures__tGetPoliticalTension.cpp.
// Name from the exe's RTTI.

#if !defined( nAsyncMapProcedures__tGetPoliticalTension_h )
#define nAsyncMapProcedures__tGetPoliticalTension_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tGetPoliticalTension : public nSwitch::tAsyncProcedure
	{
	public:
		tGetPoliticalTension( void* ctlr );		// STARFLEETOP 0x005ac284
		virtual ~tGetPoliticalTension();

		void fn_005ac33f( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the constructor stores its argument at +0x44.
		void* fCtlr;
	};
}

#endif
