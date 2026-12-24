// Unit:      unsorted/nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest__tUpdatePoliticalTensionMatrixResponse.cpp
// Functions: 0x0054e305 to 0x0054e35a, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMapProcedures__tUpdatePoliticalTensionMatrix.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tPoliticalTensionMatrix.h"

// HYPOTHESIS: only the member at +0x10, which the constructor builds, is declared.
namespace nStoredProcedureArguments { class tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixResponse : public nSwitch::tResponse
	{
	public:
		tUpdatePoliticalTensionMatrixResponse();
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tUpdatePoliticalTensionMatrixResponse* scalar_deleting_destructor( unsigned char flags );

		tPoliticalTensionMatrix m_10;
	};
}

// FUNCTION: STARFLEETOP 0x0054e305
nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixResponse::tUpdatePoliticalTensionMatrixResponse()
	: tResponse( 0 )
{
}

// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
// FUNCTION: STARFLEETOP 0x0054e33e
nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixResponse* nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tUpdatePoliticalTensionMatrixResponse::~tUpdatePoliticalTensionMatrixResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor; the constructor above makes this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054e35a ??1tUpdatePoliticalTensionMatrixResponse@tUpdatePoliticalTensionMatrixRequest@nStoredProcedureArguments@@UAE@XZ
