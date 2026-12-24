// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest__tGetCharacterPositionResponse.cpp
// Functions: 0x00553046 to 0x0055317a, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: the members are the two the destructor destroys; only it is declared besides.
namespace nStoredProcedureArguments { class tGetCharacterPositionRequest::tGetCharacterPositionResponse : public nSwitch::tResponse
	{
	public:
		virtual ~tGetCharacterPositionResponse();

		tMetaMapHex field_10;
		tHexPoint field_e0;
	};
}

// HYPOTHESIS: the original stores no vftable before the member destructors; this one does.
// FUNCTION: STARFLEETOP 0x00553090
// FUNCTION: STARFLEETOP 0x005530ac
nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionResponse::~tGetCharacterPositionResponse()
{
}
