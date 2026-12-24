//	nAsyncScoreProcedures__tInitialize.h
//
#if !defined( nAsyncScoreProcedures__tInitialize_h )
#define nAsyncScoreProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncScoreProcedures@@).
namespace nAsyncScoreProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		// The parameter name is from the validate( relay ) text; its type is not known.
		tInitialize( void* relay );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 0 and 1.
		void fn_0059c6b4( const nDataStore::tBuffer* buffer );
		void fn_0059c76d( const nDataStore::tBuffer* buffer );

	protected:
		void* fRelay;
	};
}

#endif
