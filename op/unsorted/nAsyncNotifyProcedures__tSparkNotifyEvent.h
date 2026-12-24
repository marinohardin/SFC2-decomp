//	nAsyncNotifyProcedures__tSparkNotifyEvent.h
//
//	nAsyncNotifyProcedures::tSparkNotifyEvent, a procedure of the notify server.
//
#if !defined( nAsyncNotifyProcedures__tSparkNotifyEvent_h )
#define nAsyncNotifyProcedures__tSparkNotifyEvent_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtSparkNotifyEvent@nAsyncNotifyProcedures@@).
namespace nAsyncNotifyProcedures { class tSparkNotifyEvent : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tSparkNotifyEvent( void* param_1 );
		virtual ~tSparkNotifyEvent();

		// The callback the constructor registers.
		void fn_005cb8d2( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
	};
}

#endif
