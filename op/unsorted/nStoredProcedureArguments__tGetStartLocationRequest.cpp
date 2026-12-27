// Unit:      unsorted/nStoredProcedureArguments__tGetStartLocationRequest.cpp
// Functions: 0x0054bc3d to 0x0054bcc5, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetStartLocationRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0054bc3d
nStoredProcedureArguments::tGetStartLocationRequest::tGetStartLocationRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054bc4f
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nStoredProcedureArguments::tGetStartLocationRequest* nStoredProcedureArguments::tGetStartLocationRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tGetStartLocationRequest::~tGetStartLocationRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0054bc6b
nStoredProcedureArguments::tGetStartLocationRequest::tGetStartLocationRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, int32 param_3 )
	: tRequestWithResponse( replyAddress, param_2 )
	, field_18( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x0054bcc5
nStoredProcedureArguments::tGetStartLocationRequest::~tGetStartLocationRequest()
{
}
