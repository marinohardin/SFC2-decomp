//	unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOn.h
//
//	Name from the symbol table (the constructor at 0x00601a4f).

#if !defined( nAsyncClientPlayerListProcedures__tCharacterLoggedOn_h )
#define nAsyncClientPlayerListProcedures__tCharacterLoggedOn_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientPlayerListProcedures { class tCharacterLoggedOn : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the constructor takes the owner and keeps it at +0x44.
		tCharacterLoggedOn( void* panel );
		virtual ~tCharacterLoggedOn();

	protected:
		void* field_44;
	};
}

#endif
