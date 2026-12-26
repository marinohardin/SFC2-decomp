//	tServerChallengeRequest.h
// Evidence:  class (RTTI names the class; original file unknown)

#ifndef tServerChallengeRequest_h
#define tServerChallengeRequest_h 1

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: only the constructors and the virtual members are declared; RTTI names the class.
namespace nStoredProcedureArguments { class tServerChallengeRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tServerChallengeResponse;
		tServerChallengeRequest();		// STARFLEETOP 0x0055f824
		tServerChallengeRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		virtual ~tServerChallengeRequest();
		// tStreamable's two stream slots, which the class must override: 0x005cf599 makes one.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tServerChallengeRequest* scalar_deleting_destructor( unsigned char flags );
	};

}

#endif	// tServerChallengeRequest_h
