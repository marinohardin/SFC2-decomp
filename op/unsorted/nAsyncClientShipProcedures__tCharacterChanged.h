//	unsorted/nAsyncClientShipProcedures__tCharacterChanged.h
//
//	Name from the exe's RTTI. The constructor is in its Source/MetaClient unit, the destructor
//	in the .cpp beside this header.

#if !defined( nAsyncClientShipProcedures__tCharacterChanged_h )
#define nAsyncClientShipProcedures__tCharacterChanged_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientShipProcedures { class tCharacterChanged : public nSwitch::tAsyncProcedure
	{
	public:
		// Parameter name from the validate text.
		tCharacterChanged( void* relay );
		virtual ~tCharacterChanged();
		// HYPOTHESIS: the callback registered for message 5.
		void fn_005f1a86( const nDataStore::tBuffer* buffer );
	protected:
		// HYPOTHESIS: what the relay is.
		void* field_44;
	};
}

// HYPOTHESIS: the size, from the caller's allocation.
typedef char nAsyncClientShipProcedures_tCharacterChanged_size_is_0x48[ sizeof( nAsyncClientShipProcedures::tCharacterChanged ) == 0x48 ? 1 : -1 ];

#endif
