//	nAsyncClientNewsProcedure__tGetNewsResponse.h
//
//	nAsyncClientNewsProcedure::tGetNewsResponse, the metaclient's procedure for the news
//	server's response. Its functions are in AsyncClientNewsProcedure_GetNewsResponse.cpp and
//	unsorted/nAsyncClientNewsProcedure__tGetNewsResponse.cpp.
//
//	Name from the exe's RTTI (.?AVtGetNewsResponse@nAsyncClientNewsProcedure@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b4c38 replaces only the destructor (slot 0,
//	0x005dc72c); the destructor 0x005dc748 sets the vtable and calls tAsyncProcedure's.

#if !defined( nAsyncClientNewsProcedure__tGetNewsResponse_h )
#define nAsyncClientNewsProcedure__tGetNewsResponse_h

#include "Switch/AsyncProcedure.h"

class tMetaClientNewsCtlrC;

namespace nAsyncClientNewsProcedure { class tGetNewsResponse : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: ctlr (the validate text) is the news controller.
		tGetNewsResponse( tMetaClientNewsCtlrC* ctlr );		// STARFLEETOP 0x005dc698
		virtual ~tGetNewsResponse();

		void fn_005dc753( const nDataStore::tBuffer* buffer );

	protected:
		// +0x44: the constructor stores its argument.
		tMetaClientNewsCtlrC* fCtlr;
	};
}

typedef char nAsyncClientNewsProcedure_tGetNewsResponse_size_is_0x48[ sizeof( nAsyncClientNewsProcedure::tGetNewsResponse ) == 0x48 ? 1 : -1 ];

#endif
