//	unsorted/nAsyncClientSupplyDockProcedures__tCharacterChanged.h
//
//	Name from the exe's RTTI. The constructor is in its Source/MetaClient unit, the destructor
//	in the .cpp beside this header.

#if !defined( nAsyncClientSupplyDockProcedures__tCharacterChanged_h )
#define nAsyncClientSupplyDockProcedures__tCharacterChanged_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientSupplyDockProcedures { class tCharacterChanged : public nSwitch::tAsyncProcedure
	{
	public:
		// Parameter name from the validate text.
		tCharacterChanged( void* relay );
		virtual ~tCharacterChanged();
	protected:
		// HYPOTHESIS: what the relay is.
		void* field_44;
	};
}

// HYPOTHESIS: the size, as the other procedures of this kind.
typedef char nAsyncClientSupplyDockProcedures_tCharacterChanged_size_is_0x48[ sizeof( nAsyncClientSupplyDockProcedures::tCharacterChanged ) == 0x48 ? 1 : -1 ];

#endif
