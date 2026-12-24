//	nAsyncClientPlayerProcedures__tCharacterRankChanged.h
//
#if !defined( nAsyncClientPlayerProcedures__tCharacterRankChanged_h )
#define nAsyncClientPlayerProcedures__tCharacterRankChanged_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterRankChanged@nAsyncClientPlayerProcedures@@). Only the
// destructor, the constructor and the callbacks it registers are declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterRankChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterRankChanged();
		tCharacterRankChanged();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 7 and 8.
		void fn_005fd7f9( const nDataStore::tBuffer* pBuffer );
		void fn_005fd94e( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
