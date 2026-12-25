// Unit:      unsorted/nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse.cpp
// Functions: 0x0055536f to 0x005553b7, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"
#include "unsorted/nSwitch__tResponse.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

// HYPOTHESIS: only the member at +0x10, which the destructor destroys, is declared.
namespace nStoredProcedureArguments { class tKillCharactersRequest::tKillCharactersResponse : public nSwitch::tResponse
	{
	public:
		// HYPOTHESIS: passed on to tResponse's constructor.
		tKillCharactersResponse( int32 param_1 );

		std::vector<nDatabase::tID> field_10;
	};
}

// FUNCTION: STARFLEETOP 0x0055536f
nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersResponse::tKillCharactersResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersResponse fn_005553b7_Response;

#pragma inline_depth(0)
void fn_005553b7_use( fn_005553b7_Response* response )
{
	response->fn_005553b7_Response::~fn_005553b7_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0055539b ??_GtKillCharactersResponse@tKillCharactersRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x005553b7 ??1tKillCharactersResponse@tKillCharactersRequest@nStoredProcedureArguments@@UAE@XZ
