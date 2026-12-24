//	nAsyncClientPlayerProcedures__tCharacterPrestigeChanged.h
//
#if !defined( nAsyncClientPlayerProcedures__tCharacterPrestigeChanged_h )
#define nAsyncClientPlayerProcedures__tCharacterPrestigeChanged_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterPrestigeChanged@nAsyncClientPlayerProcedures@@). Only the
// destructor, the constructor and the callbacks it registers are declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterPrestigeChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterPrestigeChanged();
		tCharacterPrestigeChanged();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 5 and 6.
		void fn_005fd471( const nDataStore::tBuffer* pBuffer );
		void fn_005fd5c6( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
