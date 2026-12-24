//	nAsyncClientPlayerProcedures__tCharacterChange.h
//
#if !defined( nAsyncClientPlayerProcedures__tCharacterChange_h )
#define nAsyncClientPlayerProcedures__tCharacterChange_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterChange@nAsyncClientPlayerProcedures@@). Only the
// destructor, the constructor and the callbacks it registers are declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterChange : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterChange();
		tCharacterChange();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 2 and 3.
		void fn_005fcce2( const nDataStore::tBuffer* pBuffer );
		void fn_005fce42( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
