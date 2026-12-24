//	nAsyncEconomyProcedures__tInitialize.h
//
#if !defined( nAsyncEconomyProcedures__tInitialize_h )
#define nAsyncEconomyProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncEconomyProcedures@@).
namespace nAsyncEconomyProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// The parameter name is from the validate( relay ) text; its type is not known.
		tInitialize( void* relay );
		virtual ~tInitialize();
		// The callbacks for the messages 0, 1 and 2, which the constructor registers.
		void fn_005a6bff( const nDataStore::tBuffer* buffer );
		void fn_005a6cb8( const nDataStore::tBuffer* buffer );
		void fn_005a6dd4( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay; 0x005a6bff calls its slot 8 and the getter 0x005a2b4a on it.
		void* field_44;
	};
}

#endif
