//	nAsyncMapProcedures__tRandomNews.h
//
//	nAsyncMapProcedures::tRandomNews, a procedure of the map server.
//
#if !defined( nAsyncMapProcedures__tRandomNews_h )
#define nAsyncMapProcedures__tRandomNews_h

#include "Switch/AsyncProcedure.h"

class tMapRelayS;

// Name from the exe's RTTI; the constructor and the virtual destructor are recovered.
namespace nAsyncMapProcedures { class tRandomNews : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter types; the map relay's factory (unsorted/fn_005C1000.cpp)
		// passes itself and its +0xd4.
		tRandomNews( tMapRelayS* param_1, void* param_2 );
		virtual ~tRandomNews();

		// The callback the constructor registers.
		void fn_005b286e( const nDataStore::tBuffer* pBuffer );

	protected:
		tMapRelayS* field_44;
		void* field_48;
	};
}

#endif
