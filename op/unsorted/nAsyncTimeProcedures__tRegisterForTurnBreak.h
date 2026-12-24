//	nAsyncTimeProcedures__tRegisterForTurnBreak.h
//
//	nAsyncTimeProcedures::tRegisterForTurnBreak, a procedure of the time server. Name from the exe's RTTI, vftable
//	0x007b4338. The constructor is 0x005c5bb4; scalar deleting destructor 0x005c5c48, destructor
//	0x005c5c64.
//
#if !defined( nAsyncTimeProcedures__tRegisterForTurnBreak_h )
#define nAsyncTimeProcedures__tRegisterForTurnBreak_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncTimeProcedures { class tRegisterForTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tRegisterForTurnBreak( void* relay );
		virtual ~tRegisterForTurnBreak();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
