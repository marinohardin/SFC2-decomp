//	tGetNearestBaseResponse.h
//
//	The nested response of nStoredProcedureArguments::tGetNearestBaseRequest.
//
#if !defined( tGetNearestBaseResponse_h )
#define tGetNearestBaseResponse_h

#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments { class tGetNearestBaseRequest::tGetNearestBaseResponse : public nSwitch::tResponse
	{
	public:
		tGetNearestBaseResponse( int32 param_1 );
		// The destructor is the implicit one: 0x0054b67f stores no vftable.

		// HYPOTHESIS: the stream members of the response; the symbol table has no names for them.
		void fn_00558d9f( nDataStore::tOutput& output ) const;
		void fn_00558dbe( nDataStore::tInput& input );

	protected:
		tHexPoint m_10;
	};

}

#endif
