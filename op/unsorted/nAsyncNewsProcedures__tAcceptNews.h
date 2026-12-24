//	nAsyncNewsProcedures__tAcceptNews.h
//
#if !defined( nAsyncNewsProcedures__tAcceptNews_h )
#define nAsyncNewsProcedures__tAcceptNews_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tReportNewsRequest.h"

// The constructor (0x005a529e) and the destructor (0x005a5382) build and destroy the member at
// +0x48.
namespace nAsyncNewsProcedures { class tAcceptNews : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tAcceptNews();
		// The parameter name is from the validate( ctlr ) text; its type is not known.
		tAcceptNews( void* ctlr );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 3 and 4.
		void fn_005a53bd( const nDataStore::tBuffer* buffer );
		void fn_005a549b( const nDataStore::tBuffer* buffer );

	protected:
		int32 field_44;
		nStoredProcedureArguments::tReportNewsRequest field_48;
	};
}

#endif
