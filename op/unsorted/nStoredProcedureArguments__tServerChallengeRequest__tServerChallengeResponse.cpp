// Unit:      unsorted/nStoredProcedureArguments__tServerChallengeRequest__tServerChallengeResponse.cpp
// Functions: 0x005cf693 to 0x005cf70b, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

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

// FUNCTION: STARFLEETOP 0x005cf693
nStoredProcedureArguments::tServerChallengeRequest::tServerChallengeResponse::tServerChallengeResponse() :
	nSwitch::tResponse( 0 )
{
}

// FUNCTION: STARFLEETOP 0x005cf6d4 ??1tServerChallengeResponse@tServerChallengeRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005cf70b
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nStoredProcedureArguments::tServerChallengeRequest::tServerChallengeResponse* nStoredProcedureArguments::tServerChallengeRequest::tServerChallengeResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tServerChallengeResponse::~tServerChallengeResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
