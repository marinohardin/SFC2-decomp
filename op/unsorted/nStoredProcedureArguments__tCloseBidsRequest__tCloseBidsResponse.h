//	nStoredProcedureArguments__tCloseBidsRequest__tCloseBidsResponse.h
//
//	The response of tCloseBidsRequest, named by the exe's RTTI (constructor 0x005566fc).
//
#if !defined( nStoredProcedureArguments__tCloseBidsRequest__tCloseBidsResponse_h )
#define nStoredProcedureArguments__tCloseBidsRequest__tCloseBidsResponse_h

#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tCloseBidsRequest.h"
#include "unsorted/nSwitch__tResponse.h"

// 0x0056a9d5 holds one in the 0x10 bytes of the base and destroys it with the base's destructor
// alone, so the destructor is the implicit one and there is no member.
namespace nStoredProcedureArguments { class tCloseBidsRequest::tCloseBidsResponse : public nSwitch::tResponse
	{
	public:
		tCloseBidsResponse();
	};
}

typedef char nStoredProcedureArguments_tCloseBidsResponse_size_is_0x10[ sizeof( nStoredProcedureArguments::tCloseBidsRequest::tCloseBidsResponse ) == 0x10 ? 1 : -1 ];

#endif
