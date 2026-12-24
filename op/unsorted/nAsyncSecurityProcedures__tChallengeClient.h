//	nAsyncSecurityProcedures__tChallengeClient.h
//
//	nAsyncSecurityProcedures::tChallengeClient, a procedure of the security server.
//
#if !defined( nAsyncSecurityProcedures__tChallengeClient_h )
#define nAsyncSecurityProcedures__tChallengeClient_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtChallengeClient@nAsyncSecurityProcedures@@).
namespace nAsyncSecurityProcedures { class tChallengeClient : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tChallengeClient( void* param_1 );
		virtual ~tChallengeClient();

		// The callback the constructor registers.
		void fn_005cf599( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
	};
}

#endif
