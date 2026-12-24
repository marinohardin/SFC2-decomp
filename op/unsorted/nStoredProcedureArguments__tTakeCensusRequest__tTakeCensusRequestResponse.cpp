// Unit:      unsorted/nStoredProcedureArguments__tTakeCensusRequest__tTakeCensusRequestResponse.cpp
// Functions: 0x00551971 to 0x00551971, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tTakeCensusRequest.h"

// FUNCTION: STARFLEETOP 0x00551971
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
nStoredProcedureArguments::tTakeCensusRequest::tTakeCensusRequestResponse* nStoredProcedureArguments::tTakeCensusRequest::tTakeCensusRequestResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tTakeCensusRequestResponse::~tTakeCensusRequestResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
