// Unit:      unsorted/nAsyncMapProcedures__tChangeHexAttribute.cpp
// Functions: 0x005a9c35 to 0x005a9c35, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad.h"

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x48, after four
// bytes of which nothing is known here.
namespace nAsyncMapProcedures { class tChangeHexAttribute : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tChangeHexAttribute();

	protected:
		int32 field_44;
		nStoredProcedureArguments::tRequestChangeHexAttribute field_48;
	};
}

// FUNCTION: STARFLEETOP 0x005a9c35
nAsyncMapProcedures::tChangeHexAttribute::~tChangeHexAttribute()
{
}
