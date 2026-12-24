// Unit:      unsorted/nStoredProcedureArguments__tServerChallengeRequest__tServerChallengeResponse.cpp
// Functions: 0x005cf693 to 0x005cf70b, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerChallengeRequest.h"

// HYPOTHESIS: only the destructor is declared; the rest of the class is not recovered.
class nStoredProcedureArguments::tServerChallengeRequest::tServerChallengeResponse
{
public:
	virtual ~tServerChallengeResponse();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tServerChallengeResponse* scalar_deleting_destructor( unsigned char flags );
};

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
