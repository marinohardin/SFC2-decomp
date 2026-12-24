//	nAsyncClientPlayerProcedures__tCharacterBidsChanged.h
//
#if !defined( nAsyncClientPlayerProcedures__tCharacterBidsChanged_h )
#define nAsyncClientPlayerProcedures__tCharacterBidsChanged_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterBidsChanged@nAsyncClientPlayerProcedures@@). Only the
// destructor, the constructor and the callbacks it registers are declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterBidsChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterBidsChanged();
		tCharacterBidsChanged();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 6 and 7.
		void fn_005fc9ff( const nDataStore::tBuffer* pBuffer );
		void fn_005fcb54( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
