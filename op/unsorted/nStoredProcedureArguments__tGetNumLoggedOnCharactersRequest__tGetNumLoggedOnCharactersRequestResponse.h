//	nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest__tGetNumLoggedOnCharactersRequestResponse.h
//
//	The response of tGetNumLoggedOnCharactersRequest (constructor 0x00555213).
//
#if !defined( nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest__tGetNumLoggedOnCharactersRequestResponse_h )
#define nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest__tGetNumLoggedOnCharactersRequestResponse_h

#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments { class tGetNumLoggedOnCharactersRequest::tGetNumLoggedOnCharactersRequestResponse : public nSwitch::tResponse
	{
	public:
		tGetNumLoggedOnCharactersRequestResponse();
		tGetNumLoggedOnCharactersRequestResponse( int32 param_1, int32 param_2 );

		// HYPOTHESIS: the meaning; the second argument of 0x00555213, presumably the count.
		int32 m_10;
	};

}

#endif
