//	nAsyncMapProcedures__tRandomNews.h
//
//	nAsyncMapProcedures::tRandomNews, a procedure of the map server.
//
#if !defined( nAsyncMapProcedures__tRandomNews_h )
#define nAsyncMapProcedures__tRandomNews_h

#include <string>

#include "Switch/AsyncProcedure.h"

class tMapRelayS;
class tHexPoint;

// Name from the exe's RTTI; the constructor and the virtual destructor are recovered.
namespace nAsyncMapProcedures { class tRandomNews : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter types; the map relay's factory (unsorted/tMapRelayS_005C11CB.cpp)
		// passes itself and its +0xd4.
		tRandomNews( tMapRelayS* param_1, void* param_2 );
		virtual ~tRandomNews();

		// The callback the constructor registers.
		void fn_005b286e( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: taken to be this class's: its page neighbour is the callback above, and
		// both read the object at +0x48. The first returns a string: 0x005b286e copies its result
		// with the string's copy constructor and destroys it as a string.
		std::string fn_005b2d2c();
		tHexPoint fn_005b2d56();

	protected:
		tMapRelayS* field_44;
		void* field_48;
	};
}

#endif
