//	nAsyncClientPlayerProcedures__tGetSupplyDockInfo.h
//
#if !defined( nAsyncClientPlayerProcedures__tGetSupplyDockInfo_h )
#define nAsyncClientPlayerProcedures__tGetSupplyDockInfo_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtGetSupplyDockInfo@nAsyncClientPlayerProcedures@@). Only the
// destructor, the constructor and the callbacks it registers are declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tGetSupplyDockInfo : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetSupplyDockInfo();
		tGetSupplyDockInfo();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 4 and 5.
		void fn_005fdb0f( const nDataStore::tBuffer* pBuffer );
		void fn_005fdc04( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
