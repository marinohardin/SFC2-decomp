// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest__tGetCharacterShipIDsResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "Common/Database/DatabaseID.h"
#include <vector>

namespace nStoredProcedureArguments { class tGetCharacterShipIDsRequest::tGetCharacterShipIDsResponse : public nSwitch::tResponse
	{
	public:
		tGetCharacterShipIDsResponse();
		// The destructor is the implicit one: 0x00553585 stores no vftable.

	protected:
		std::vector< nDatabase::tID > m_10;
	};

}

// FUNCTION: STARFLEETOP 0x00553540
nStoredProcedureArguments::tGetCharacterShipIDsRequest::tGetCharacterShipIDsResponse::tGetCharacterShipIDsResponse()
	: tResponse( 0 )
{
}

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00553585 ??1tGetCharacterShipIDsResponse@tGetCharacterShipIDsRequest@nStoredProcedureArguments@@UAE@XZ
