//	nStoredProcedureArguments__tGetStartLocationRequest.h
//
//	Names from the exe's RTTI: the request and its response. The response's functions are in
//	unsorted/nStoredProcedureArguments__tGetStartLocationRequest__tGetStartLocationResponse.cpp.
//
#if !defined( nStoredProcedureArguments__tGetStartLocationRequest_h )
#define nStoredProcedureArguments__tGetStartLocationRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tHexPoint.h"

// Vftable 0x007b0eec. The constructors are 0x0054bc3d and 0x0054bc6b, the destructor
// (0x0054bcc5) stores the vtable pointer. The two stream functions are shared with
// tEconomicStatusRequest (0x0054ee75, 0x0054b5e9).
namespace nStoredProcedureArguments { class tGetStartLocationRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetStartLocationResponse;

		tGetStartLocationRequest();
		// HYPOTHESIS: the third argument's meaning; 0x0054bc6b stores it at +0x18.
		tGetStartLocationRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, int32 param_3 );
		virtual ~tGetStartLocationRequest();
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tGetStartLocationRequest* scalar_deleting_destructor( unsigned char flags );
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		int32 field_18;
	};

}

// HYPOTHESIS: 0x1c, the end of the last member the constructors write; no allocation confirms it.
typedef char nStoredProcedureArguments_tGetStartLocationRequest_size_is_0x1c[ sizeof( nStoredProcedureArguments::tGetStartLocationRequest ) == 0x1c ? 1 : -1 ];

namespace nStoredProcedureArguments { class tGetStartLocationRequest::tGetStartLocationResponse : public nSwitch::tResponse
	{
	public:
		tGetStartLocationResponse();
		// HYPOTHESIS: the parameters' meaning.
		tGetStartLocationResponse( int32 param_1, const tHexPoint& param_2 );
		// The destructor is the implicit one: 0x0054bbae stores no vftable.

	protected:
		tHexPoint m_10;
	};

}

// HYPOTHESIS: the size follows from the member; no allocation confirms it.
typedef char nStoredProcedureArguments_tGetStartLocationRequest_tGetStartLocationResponse_size_is_0x24[ sizeof( nStoredProcedureArguments::tGetStartLocationRequest::tGetStartLocationResponse ) == 0x24 ? 1 : -1 ];

#endif
