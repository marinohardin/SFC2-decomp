//	tServerChallengeRequest.h
// Evidence:  class (RTTI names the class; original file unknown)

#ifndef tServerChallengeRequest_h
#define tServerChallengeRequest_h 1

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: only the constructor is declared; RTTI names the class.
namespace nStoredProcedureArguments { class tServerChallengeRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tServerChallengeResponse;
		tServerChallengeRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		virtual ~tServerChallengeRequest();
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tServerChallengeRequest* scalar_deleting_destructor( unsigned char flags );
	};

}

#endif	// tServerChallengeRequest_h
