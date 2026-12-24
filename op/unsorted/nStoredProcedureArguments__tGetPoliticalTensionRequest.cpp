// Unit:      unsorted/nStoredProcedureArguments__tGetPoliticalTensionRequest.cpp
// Functions: 0x0054ba49 to 0x0054bb10, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionRequest.h"
#include "Common/DataStore/DataStoreInput.h"

// MATCH-ONLY: the deleting destructor has no source line, and this unit emits no vftable, so it
// is written out as a member; with inline expansion off it calls the implicit destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x0054ba63
nStoredProcedureArguments::tGetPoliticalTensionRequest* nStoredProcedureArguments::tGetPoliticalTensionRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tGetPoliticalTensionRequest::~tGetPoliticalTensionRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth()

// MATCH-ONLY: with inline expansion off, operator>>( float& ) is called, as the original calls it.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x0054bb10
void nStoredProcedureArguments::tGetPoliticalTensionRequest::fn_0054bb10( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18 >> field_1c;
}
#pragma inline_depth()
