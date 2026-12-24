//	nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest.h
//
//	nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest, the economy server's request for
//	the number of characters logged on. Name from the exe's RTTI
//	(.?AVtGetNumLoggedOnCharactersRequest@nStoredProcedureArguments@@, derived from
//	nSwitch::tRequestWithResponse); its vtable is 0x007b1894. Constructors 0x0055526b and
//	0x005552e1, destructor 0x005552f7, StreamOut 0x00555302.

#if !defined( nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest_h )
#define nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest_h

#include "Common/BaseTypes.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

	// HYPOTHESIS: the parameter types and the member follow how 0x005a7296 builds one.
namespace nStoredProcedureArguments { class tGetNumLoggedOnCharactersRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetNumLoggedOnCharactersRequestResponse;

		// 0x005552e1 calls tRequestWithResponse's constructor without arguments and clears +0x18.
		tGetNumLoggedOnCharactersRequest();
		tGetNumLoggedOnCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, int32 param_3 );
		virtual ~tGetNumLoggedOnCharactersRequest();

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: StreamOut (0x00555302) writes one byte of it, so it may be a bool.
		int8u field_18;
	};
}

typedef char nStoredProcedureArguments_tGetNumLoggedOnCharactersRequest_size_is_0x1c[ sizeof( nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest ) == 0x1c ? 1 : -1 ];

#endif
