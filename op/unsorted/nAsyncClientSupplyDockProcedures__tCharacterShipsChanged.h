//	unsorted/nAsyncClientSupplyDockProcedures__tCharacterShipsChanged.h
//
//	Name from the exe's RTTI. The constructor is in its Source/MetaClient unit, the destructor
//	in the .cpp beside this header.

#if !defined( nAsyncClientSupplyDockProcedures__tCharacterShipsChanged_h )
#define nAsyncClientSupplyDockProcedures__tCharacterShipsChanged_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientSupplyDockProcedures { class tCharacterShipsChanged : public nSwitch::tAsyncProcedure
	{
	public:
		// Parameter name from the validate text.
		tCharacterShipsChanged( void* relay );
		virtual ~tCharacterShipsChanged();
		// HYPOTHESIS: the callback registered for message 5.
		void fn_005f4827( const nDataStore::tBuffer* buffer );
	protected:
		// HYPOTHESIS: what the relay is.
		void* field_44;
	};
}

// HYPOTHESIS: the size, as the other procedures of this kind.
typedef char nAsyncClientSupplyDockProcedures_tCharacterShipsChanged_size_is_0x48[ sizeof( nAsyncClientSupplyDockProcedures::tCharacterShipsChanged ) == 0x48 ? 1 : -1 ];

#endif
