//	nAsyncEconomyProcedures__tInitialize.h
//
#if !defined( nAsyncEconomyProcedures__tInitialize_h )
#define nAsyncEconomyProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncEconomyProcedures@@).
namespace nAsyncEconomyProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		// HYPOTHESIS: a message callback of this class, as 0x0059c6b4 is of the score procedures'
		// tInitialize; it follows this class's destructor in the exe.
		void fn_005a6bff( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay; 0x005a6bff calls its slot 8 and the getter 0x005a2b4a on it.
		void* field_44;
	};
}

#endif
