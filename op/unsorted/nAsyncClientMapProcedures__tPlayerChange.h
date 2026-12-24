//	nAsyncClientMapProcedures__tPlayerChange.h
//
//	Name from the exe's RTTI (.?AVtPlayerChange@nAsyncClientMapProcedures@@), vftable 0x007b4e74. The
//	constructor is 0x005e0466; scalar deleting destructor 0x005e04ce, destructor 0x005e04ea.
//
#if !defined( nAsyncClientMapProcedures__tPlayerChange_h )
#define nAsyncClientMapProcedures__tPlayerChange_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMapProcedures { class tPlayerChange : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tPlayerChange( void* relay );
		virtual ~tPlayerChange();
		// HYPOTHESIS: the callback for the message the constructor registers, 7.
		void fn_005e04f5( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
