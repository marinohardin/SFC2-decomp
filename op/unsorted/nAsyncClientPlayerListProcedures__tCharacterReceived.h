//	unsorted/nAsyncClientPlayerListProcedures__tCharacterReceived.h
//
//	Name from the exe's RTTI (.?AVtCharacterReceived@nAsyncClientPlayerListProcedures@@).

#if !defined( nAsyncClientPlayerListProcedures__tCharacterReceived_h )
#define nAsyncClientPlayerListProcedures__tCharacterReceived_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientPlayerListProcedures { class tCharacterReceived : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the constructor takes the owner and keeps it at +0x44.
		tCharacterReceived( void* panel );
		virtual ~tCharacterReceived();

	protected:
		void* field_44;
	};
}

#endif
