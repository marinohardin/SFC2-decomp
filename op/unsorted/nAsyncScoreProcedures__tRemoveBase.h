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

	protected:
		tHexPoint field_44;
		// HYPOTHESIS: the rest of the 0x60 bytes 0x005a31fe allocates.
		char field_tail[0x60 - 0x44 - sizeof( tHexPoint )];
	};
}
