//	unsorted/nAsyncClientPlayerListProcedures__tInitialize.h
//
//	Name from the exe's RTTI (.?AVtInitialize@nAsyncClientPlayerListProcedures@@).

#if !defined( nAsyncClientPlayerListProcedures__tInitialize_h )
#define nAsyncClientPlayerListProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientPlayerListProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		// The parameter name is from the validate( relay ) text; its type is not known.
		tInitialize( void* relay );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 0 and 1.
		void fn_00601fec( const nDataStore::tBuffer* buffer );
		void fn_006020f9( const nDataStore::tBuffer* buffer );

	protected:
		void* fRelay;
	};
}

#endif
