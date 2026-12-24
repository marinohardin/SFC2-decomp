//	nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate__tGetAllLoggedOnAICharactersForUpdateResponse.h
//
//	The response of tGetAllLoggedOnAICharactersForUpdate (constructor 0x00552c2e).
//
#if !defined( nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate__tGetAllLoggedOnAICharactersForUpdateResponse_h )
#define nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate__tGetAllLoggedOnAICharactersForUpdateResponse_h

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

#endif
