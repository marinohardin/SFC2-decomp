// Unit:      unsorted/nStoredProcedureArguments__tGetStartLocationRequest__tGetStartLocationResponse.cpp

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the request is declared nowhere else; only its nested response is needed.
namespace nStoredProcedureArguments { class tGetStartLocationRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetStartLocationResponse;
	};

}

namespace nStoredProcedureArguments { class tGetStartLocationRequest::tGetStartLocationResponse : public nSwitch::tResponse
	{
	public:
		tGetStartLocationResponse();
		// The destructor is the implicit one: 0x0054bbae stores no vftable.

	protected:
		tHexPoint m_10;
	};

}

// FUNCTION: STARFLEETOP 0x0054bb59
nStoredProcedureArguments::tGetStartLocationRequest::tGetStartLocationResponse::tGetStartLocationResponse()
	: tResponse( 0 )
{
}

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054bbae ??1tGetStartLocationResponse@tGetStartLocationRequest@nStoredProcedureArguments@@UAE@XZ
