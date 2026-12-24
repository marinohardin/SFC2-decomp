// nAsyncTimeProcedures::tRegisterForTurnBreak, shared by its unit file and
// unsorted/nAsyncTimeProcedures__tRegisterForTurnBreak.cpp.
// Name from the exe's RTTI (.?AVtRegisterForTurnBreak@nAsyncTimeProcedures@@).

#if !defined( nAsyncTimeProcedures__tRegisterForTurnBreak_h )
#define nAsyncTimeProcedures__tRegisterForTurnBreak_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncTimeProcedures { class tRegisterForTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		tRegisterForTurnBreak( void* relay );		// STARFLEETOP 0x005c5bb4
		virtual ~tRegisterForTurnBreak();

		void fn_005c5c6f( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the constructor stores its argument at +0x44.
		void* fRelay;
	};
}

#endif
