//	nStoredProcedureArguments__tServerChallengeRequest__tServerChallengeResponse.h
//
//	The answer to a tServerChallengeRequest; its functions are in the .cpp of the same name.
//
#if !defined( nStoredProcedureArguments__tServerChallengeRequest__tServerChallengeResponse_h )
#define nStoredProcedureArguments__tServerChallengeRequest__tServerChallengeResponse_h

#include "unsorted/tServerChallengeRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include <string>

// HYPOTHESIS: only the string at +0x10 is recovered. The destructor is implicit: the original's
// stores no vtable pointer.
class nStoredProcedureArguments::tServerChallengeRequest::tServerChallengeResponse : public nSwitch::tResponse
{
public:
	tServerChallengeResponse();
	std::string field_10;
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tServerChallengeResponse* scalar_deleting_destructor( unsigned char flags );
};

#endif
