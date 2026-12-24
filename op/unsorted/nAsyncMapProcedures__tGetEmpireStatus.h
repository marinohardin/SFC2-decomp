// nAsyncMapProcedures::tGetEmpireStatus, shared by its unit file and
// unsorted/nAsyncMapProcedures__tGetEmpireStatus.cpp.
// Name from the exe's RTTI.

#if !defined( nAsyncMapProcedures__tGetEmpireStatus_h )
#define nAsyncMapProcedures__tGetEmpireStatus_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tGetEmpireStatus : public nSwitch::tAsyncProcedure
	{
	public:
		tGetEmpireStatus( void* control );		// STARFLEETOP 0x005aba18
		virtual ~tGetEmpireStatus();

		void fn_005abad3( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the constructor stores its argument at +0x44.
		void* fControl;
	};
}

#endif
