//	unsorted/nAsyncClientPlayerListProcedures__tInitialize.h
//
//	Name from the exe's RTTI (.?AVtInitialize@nAsyncClientPlayerListProcedures@@).

#if !defined( nAsyncClientPlayerListProcedures__tInitialize_h )
#define nAsyncClientPlayerListProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientPlayerListProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the constructor takes the owner and keeps it at +0x44.
		tInitialize( void* panel );
		virtual ~tInitialize();

	protected:
		void* field_44;
	};
}

#endif
