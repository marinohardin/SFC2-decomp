// Unit:      unsorted/nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate__tGetAllLoggedOnAICharactersForUpdateResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tServCharacter.h"
#include <vector>

namespace nStoredProcedureArguments { class tGetAllLoggedOnAICharactersForUpdate::tGetAllLoggedOnAICharactersForUpdateResponse : public nSwitch::tResponse
	{
	public:
		tGetAllLoggedOnAICharactersForUpdateResponse( int32 param_1 );
		// The destructor is the implicit one: 0x00552c76 stores no vftable.

	protected:
		std::vector< tServCharacter > m_10;
	};

}

// FUNCTION: STARFLEETOP 0x00552c2e
nStoredProcedureArguments::tGetAllLoggedOnAICharactersForUpdate::tGetAllLoggedOnAICharactersForUpdateResponse::tGetAllLoggedOnAICharactersForUpdateResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00552c76 ??1tGetAllLoggedOnAICharactersForUpdateResponse@tGetAllLoggedOnAICharactersForUpdate@nStoredProcedureArguments@@UAE@XZ
