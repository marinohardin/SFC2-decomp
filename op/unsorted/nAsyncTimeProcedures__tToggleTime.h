//	nAsyncTimeProcedures__tToggleTime.h
//
//	nAsyncTimeProcedures::tToggleTime, a procedure of the time server.
//
#if !defined( nAsyncTimeProcedures__tToggleTime_h )
#define nAsyncTimeProcedures__tToggleTime_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtToggleTime@nAsyncTimeProcedures@@).
namespace nAsyncTimeProcedures { class tToggleTime : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tToggleTime( void* param_1 );
		virtual ~tToggleTime();

		// The callback the constructor registers.
		void fn_005c5f1e( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
	};
}

#endif
