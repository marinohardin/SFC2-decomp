//	nStoredProcedureArguments__tGetCharacterShipIDsRequest__tGetCharacterShipIDsResponse.h
//
#if !defined( nStoredProcedureArguments__tGetCharacterShipIDsRequest__tGetCharacterShipIDsResponse_h )
#define nStoredProcedureArguments__tGetCharacterShipIDsRequest__tGetCharacterShipIDsResponse_h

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

#endif
