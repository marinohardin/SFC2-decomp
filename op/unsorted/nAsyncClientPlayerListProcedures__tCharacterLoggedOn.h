//	unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOn.h
//
#if !defined( nAsyncClientPlayerListProcedures__tCharacterLoggedOn_h )
#define nAsyncClientPlayerListProcedures__tCharacterLoggedOn_h

#include "Switch/AsyncProcedure.h"

class tMetaClientPlayerListPanel;

// Name from the exe's RTTI (.?AVtCharacterLoggedOn@nAsyncClientPlayerListProcedures@@).
namespace nAsyncClientPlayerListProcedures { class tCharacterLoggedOn : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterLoggedOn();
		// The parameter name is from the validate( relay ) text. HYPOTHESIS: its type is the
		// one 0x00601ca9, the second callback, uses the member as.
		tCharacterLoggedOn( tMetaClientPlayerListPanel* relay );
		// HYPOTHESIS: the callback for message 2.
		void fn_00601b33( const nDataStore::tBuffer* buffer );

	protected:
		tMetaClientPlayerListPanel* fRelay;
	};
}

#endif
