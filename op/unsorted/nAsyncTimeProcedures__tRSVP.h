//	nAsyncTimeProcedures__tRSVP.h
//
//	Name from the exe's RTTI (.?AVtRSVP@nAsyncTimeProcedures@@), vftable 0x007b4364. The constructor
//	is 0x005c5dcb; scalar deleting destructor 0x005c5e33, destructor 0x005c5e4f.
//
#if !defined( nAsyncTimeProcedures__tRSVP_h )
#define nAsyncTimeProcedures__tRSVP_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncTimeProcedures { class tRSVP : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tRSVP( void* relay );
		virtual ~tRSVP();

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
