// Unit:      unsorted/nStoredProcedureArguments__tGetNearestBaseRequest__tGetNearestBaseResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments { class tGetNearestBaseRequest::tGetNearestBaseResponse : public nSwitch::tResponse
	{
	public:
		tGetNearestBaseResponse( int32 param_1 );
		// The destructor is the implicit one: 0x0054b67f stores no vftable.

	protected:
		tHexPoint m_10;
	};

}

// FUNCTION: STARFLEETOP 0x0054b627
nStoredProcedureArguments::tGetNearestBaseRequest::tGetNearestBaseResponse::tGetNearestBaseResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054b67f ??1tGetNearestBaseResponse@tGetNearestBaseRequest@nStoredProcedureArguments@@UAE@XZ
