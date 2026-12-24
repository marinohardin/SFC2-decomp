//	unsorted/nAsyncScoreProcedures__tRemoveBase.h

#pragma once

#include "Switch/AsyncProcedure.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: only what the destructor needs is declared.
namespace nAsyncScoreProcedures { class tRemoveBase : public nSwitch::tAsyncProcedure
	{
	public:
		// The constructor, 0x005a21bb.
		tRemoveBase();
		virtual ~tRemoveBase();
		// The callbacks the constructor registers for messages 5 to 7.
		void fn_005a22cd( const nDataStore::tBuffer* pBuffer );
		void fn_005a248e( const nDataStore::tBuffer* pBuffer );
		void fn_005a25ce( const nDataStore::tBuffer* pBuffer );

	protected:
		tHexPoint field_44;
		// HYPOTHESIS: the rest of the 0x60 bytes 0x005a31fe allocates.
		char field_tail[0x60 - 0x44 - sizeof( tHexPoint )];
	};
}
