//	nAsyncNewsProcedures__tInitialize.h
//
#if !defined( nAsyncNewsProcedures__tInitialize_h )
#define nAsyncNewsProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncNewsProcedures@@).
namespace nAsyncNewsProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		// The parameter name is from the validate( relay ) text; its type is not known.
		tInitialize( void* relay );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 0 and 1.
		void fn_005a5677( const nDataStore::tBuffer* buffer );
		void fn_005a5774( const nDataStore::tBuffer* buffer );

	protected:
		void* fRelay;
	};
}

#endif
