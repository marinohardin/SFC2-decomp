// Unit:      unsorted/nStoredProcedureArguments__tLogonInformationRequest.cpp
// Functions: 0x0054bcf1 to 0x0054bd42, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tLogonInformationRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054bcf1
tLogonInformationRequest::tLogonInformationRequest( int32 param_1 )
{
	field_18 = param_1;
}

// FUNCTION: STARFLEETOP 0x0054bd0c
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tLogonInformationRequest* tLogonInformationRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tLogonInformationRequest::~tLogonInformationRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

}
