//	tGetPoliticalTensionResponse.h
//
//	The nested response of nStoredProcedureArguments::tGetPoliticalTensionRequest.
//
#if !defined( tGetPoliticalTensionResponse_h )
#define tGetPoliticalTensionResponse_h

#include <string>

#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tPoliticalTensionMatrix.h"

namespace nStoredProcedureArguments { class tGetPoliticalTensionRequest::tGetPoliticalTensionResponse : public nSwitch::tResponse
	{
	public:
		tGetPoliticalTensionResponse();
		// HYPOTHESIS: the parameter types; the bytes show two objects passed by address.
		tGetPoliticalTensionResponse( const tGetPoliticalTensionRequest& request, tPoliticalTensionMatrix& matrix );
		virtual ~tGetPoliticalTensionResponse();
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		std::string field_10;
	};
}

#endif
