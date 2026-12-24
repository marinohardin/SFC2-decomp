//	nAsyncNewsProcedures__tRequestNews.h
//
//	nAsyncNewsProcedures::tRequestNews, the news server's procedure that answers a request
//	for news.
//
#if !defined( nAsyncNewsProcedures__tRequestNews_h )
#define nAsyncNewsProcedures__tRequestNews_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x48, after four
// bytes of which nothing is known here.
namespace nAsyncNewsProcedures { class tRequestNews : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestNews();

		// HYPOTHESIS: the callback for the database's answer; the class is taken from the
		// request at +0x48 and the response the function reads.
		void fn_005a59a1( const nDataStore::tBuffer* pBuffer );

	protected:
		int32 field_44;
		nStoredProcedureArguments::tGetNewsRequest field_48;
	};
}

#endif
