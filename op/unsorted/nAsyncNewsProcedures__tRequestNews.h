//	nAsyncNewsProcedures__tRequestNews.h
//
#if !defined( nAsyncNewsProcedures__tRequestNews_h )
#define nAsyncNewsProcedures__tRequestNews_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"

// The constructor (0x005a57b8) and the destructor (0x005a589c) build and destroy the member at
// +0x48.
namespace nAsyncNewsProcedures { class tRequestNews : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestNews();
		// The parameter name is from the validate( ctlr ) text; its type is not known.
		tRequestNews( void* ctlr );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 2 and 3.
		void fn_005a58d7( const nDataStore::tBuffer* buffer );
		void fn_005a59a1( const nDataStore::tBuffer* buffer );

	protected:
		int32 field_44;
		nStoredProcedureArguments::tGetNewsRequest field_48;
	};
}

#endif
