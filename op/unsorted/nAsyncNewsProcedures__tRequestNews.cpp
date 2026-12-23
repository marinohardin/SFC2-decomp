// Unit:      unsorted/nAsyncNewsProcedures__tRequestNews.cpp
// Functions: 0x005a589c to 0x005a589c, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x48, after four
// bytes of which nothing is known here.
namespace nAsyncNewsProcedures { class tRequestNews : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestNews();

	protected:
		int32 field_44;
		nStoredProcedureArguments::tGetNewsRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x005a589c
nAsyncNewsProcedures::tRequestNews::~tRequestNews()
{
}
