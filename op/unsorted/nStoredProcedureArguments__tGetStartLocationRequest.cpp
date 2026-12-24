// Unit:      unsorted/nStoredProcedureArguments__tGetStartLocationRequest.cpp
// Functions: 0x0054bc3d to 0x0054bcc5, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetStartLocationRequest.h"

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
