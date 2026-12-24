//	nAsyncClientPlayerProcedures__tPlayerTeleported.h
//
#if !defined( nAsyncClientPlayerProcedures__tPlayerTeleported_h )
#define nAsyncClientPlayerProcedures__tPlayerTeleported_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtPlayerTeleported@nAsyncClientPlayerProcedures@@). Only the
// destructor, the constructor and the callbacks it registers are declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tPlayerTeleported : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tPlayerTeleported();
		tPlayerTeleported();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 3 and 4.
		void fn_005fe1a3( const nDataStore::tBuffer* pBuffer );
		void fn_005fe2f8( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
