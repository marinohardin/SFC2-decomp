//	nAsyncSecurityProcedures__tDisconnectAuthenticatedClient.h
//
//	Name from the exe's RTTI (.?AVtDisconnectAuthenticatedClient@nAsyncSecurityProcedures@@),
//	vftable 0x007b47c0. The constructor is 0x005cf748; scalar deleting destructor 0x005cf7b0,
//	destructor 0x005cf7cc.
//
#if !defined( nAsyncSecurityProcedures__tDisconnectAuthenticatedClient_h )
#define nAsyncSecurityProcedures__tDisconnectAuthenticatedClient_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncSecurityProcedures { class tDisconnectAuthenticatedClient : public nSwitch::tAsyncProcedure
	{
	public:
		tDisconnectAuthenticatedClient( void* relay );
		virtual ~tDisconnectAuthenticatedClient();
		// HYPOTHESIS: the callback for the message the constructor registers, 4.
		void fn_005cf7d7( const nDataStore::tBuffer* buffer );

	private:
		// HYPOTHESIS: the relay that starts the procedure; its type is not recovered.
		void* field_44;
	};
}

#endif
