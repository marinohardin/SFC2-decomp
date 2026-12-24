// Unit:      unsorted/nStoredProcedureArguments__tServerChallengeRequest.cpp
// Functions: 0x0055f824 to 0x0055f8a6, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: only the constructor is declared; RTTI names the class.
	class tServerChallengeRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tServerChallengeRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		virtual ~tServerChallengeRequest();
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tServerChallengeRequest* scalar_deleting_destructor( unsigned char flags );
	};

// FUNCTION: STARFLEETOP 0x0055f836
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tServerChallengeRequest* tServerChallengeRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tServerChallengeRequest::~tServerChallengeRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0055f852
tServerChallengeRequest::tServerChallengeRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

}
