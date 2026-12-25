//	nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest__tUpdatePoliticalTensionMatrixResponse.h
//
//	The response of the request that updates the political tension matrix. Constructor
//	0x0054e305, destructor 0x0054e35a.
//
#if !defined( nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest__tUpdatePoliticalTensionMatrixResponse_h )
#define nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest__tUpdatePoliticalTensionMatrixResponse_h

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

#endif
