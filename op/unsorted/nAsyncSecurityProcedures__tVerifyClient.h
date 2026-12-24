//	nAsyncSecurityProcedures__tVerifyClient.h
//
//	The security server's verify client procedure. Only what the rebuilt functions need is
//	declared yet.
//
#if !defined( nAsyncSecurityProcedures__tVerifyClient_h )
#define nAsyncSecurityProcedures__tVerifyClient_h

#include <string>
#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtVerifyClient@nAsyncSecurityProcedures@@).
namespace nAsyncSecurityProcedures { class tVerifyClient : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tVerifyClient( void* param_1 );
		virtual ~tVerifyClient();

		// The callback the constructor registers.
		void fn_005cfa62( const nDataStore::tBuffer* pBuffer );

	protected:
		// HYPOTHESIS: the meaning of the unnamed members is not known; the constructor clears
		// the byte at +0x5c and sets the one at +0x5d.
		void* field_44;
		tOptex field_48;
		bool field_5c;
		bool field_5d;
		std::string field_60;
	};
}

typedef char nAsyncSecurityProcedures_tVerifyClient_size_is_0x70[ sizeof( nAsyncSecurityProcedures::tVerifyClient ) == 0x70 ? 1 : -1 ];

#endif
