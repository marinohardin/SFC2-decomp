//	nStoredProcedureArguments__tRegisterForNotify__tRegisterForNotifyResponse.h
//
//	The answer to a tRegisterForNotify request; its functions are in the .cpp of the same name.
//
#if !defined( nStoredProcedureArguments__tRegisterForNotify__tRegisterForNotifyResponse_h )
#define nStoredProcedureArguments__tRegisterForNotify__tRegisterForNotifyResponse_h

#include "unsorted/nStoredProcedureArguments__tRegisterForNotify.h"
#include "unsorted/nSwitch__tResponse.h"

// HYPOTHESIS: only the member at +0x10, which the destructor destroys, is declared.
namespace nStoredProcedureArguments { class tRegisterForNotify::tRegisterForNotifyResponse : public nSwitch::tResponse
	{
	public:
		tRegisterForNotifyResponse();
		tRegisterForNotifyResponse( const tNotify& notify );
		tNotify field_10;
	};
}

#endif
