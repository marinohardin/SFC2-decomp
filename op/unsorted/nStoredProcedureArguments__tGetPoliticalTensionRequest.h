//	nStoredProcedureArguments__tGetPoliticalTensionRequest.h
#if !defined( nStoredProcedureArguments__tGetPoliticalTensionRequest_h )
#define nStoredProcedureArguments__tGetPoliticalTensionRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"

// HYPOTHESIS: only what the stream functions need is declared.
namespace nStoredProcedureArguments { class tGetPoliticalTensionRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetPoliticalTensionResponse;

		// HYPOTHESIS: a stream-in by its body, in vftable slot 2 (vfunction3's) of this class and of
		// tScrapShipsRequest.
		void fn_0054bb10( nDataStore::tInput& input );

		float field_18;
		float field_1c;
	};
}

#endif
