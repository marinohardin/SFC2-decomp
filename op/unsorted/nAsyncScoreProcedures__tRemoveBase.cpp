// Unit:      unsorted/nAsyncScoreProcedures__tRemoveBase.cpp
// Functions: 0x005a2292 to 0x005a2292, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: only what the destructor needs is declared.
namespace nAsyncScoreProcedures { class tRemoveBase : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRemoveBase();

	protected:
		tHexPoint field_44;
	};
}

// FUNCTION: STARFLEETOP 0x005a2292
nAsyncScoreProcedures::tRemoveBase::~tRemoveBase()
{
}
