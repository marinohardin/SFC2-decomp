// Unit:      unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest__tGetPoliticalTensionMatrixResponse.cpp
// Functions: 0x0054e1fd to 0x0054e252, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tGetPoliticalTensionMatrixResponse_IMPLICIT_DESTRUCTOR	// MATCH-ONLY: see the header
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054e1f1
void fn_0054e1f1() { atexit( fn_004bd431 ); }

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054e1fd
tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse::tGetPoliticalTensionMatrixResponse()
	: tResponse( 0 )
{
}

// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
// FUNCTION: STARFLEETOP 0x0054e236
tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse* tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tGetPoliticalTensionMatrixResponse::~tGetPoliticalTensionMatrixResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor; the constructor above makes this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054e252 ??1tGetPoliticalTensionMatrixResponse@tGetPoliticalTensionMatrixRequest@nStoredProcedureArguments@@UAE@XZ
